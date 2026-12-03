// SPDX-License-Identifier: MIT
#include "GuestElf.h"
#include "GuestMemoryView.h"

#include <algorithm>
#include <bit>
#include <cstring>
#include <elf.h>
#include <optional>
#include <vector>

namespace Switch2Guest {
namespace {
constexpr uint64_t MaxPieSpan = 16 * 1024 * 1024;
constexpr uint64_t PageDown(uint64_t Address) { return Address & ~(PageSize - 1); }
constexpr uint64_t PageUp(uint64_t Address) { return PageDown(Address + PageSize - 1); }

struct ElfLayout {
  ElfImage Image;
  bool Fixed {};
  uint64_t End {};
  std::optional<uint64_t> ProgramHeaders;
};

// The fields of the ELF header the loader reads, widened from either class.
struct ElfHeaderView {
  uint16_t Type, Machine, HeaderSize, PhEntrySize, PhCount;
  uint32_t Version;
  uint64_t Entry, PhOffset;
  uint8_t Class, Data, IdentVersion;
};

bool ReadHeader(std::span<const uint8_t> File, ElfHeaderView& View) {
  if (File.size() < EI_NIDENT || std::memcmp(File.data(), ELFMAG, SELFMAG) != 0) return false;
  View.Class = File[EI_CLASS];
  View.Data = File[EI_DATA];
  View.IdentVersion = File[EI_VERSION];
  if (View.Class == ELFCLASS64) {
    Elf64_Ehdr Header {};
    if (File.size() < sizeof(Header)) return false;
    std::memcpy(&Header, File.data(), sizeof(Header));
    View.Type = Header.e_type;
    View.Machine = Header.e_machine;
    View.HeaderSize = Header.e_ehsize;
    View.PhEntrySize = Header.e_phentsize;
    View.PhCount = Header.e_phnum;
    View.Version = Header.e_version;
    View.Entry = Header.e_entry;
    View.PhOffset = Header.e_phoff;
    return true;
  }
  if (View.Class == ELFCLASS32) {
    Elf32_Ehdr Header {};
    if (File.size() < sizeof(Header)) return false;
    std::memcpy(&Header, File.data(), sizeof(Header));
    View.Type = Header.e_type;
    View.Machine = Header.e_machine;
    View.HeaderSize = Header.e_ehsize;
    View.PhEntrySize = Header.e_phentsize;
    View.PhCount = Header.e_phnum;
    View.Version = Header.e_version;
    View.Entry = Header.e_entry;
    View.PhOffset = Header.e_phoff;
    return true;
  }
  return false;
}

// Program header Index of the table at PhOffset, widened to the 64-bit form for either class.
Elf64_Phdr ReadProgramHeader(std::span<const uint8_t> File, const ElfHeaderView& Header, size_t Index) {
  Elf64_Phdr Ph {};
  if (Header.Class == ELFCLASS32) {
    Elf32_Phdr Small {};
    std::memcpy(&Small, File.data() + Header.PhOffset + Index * sizeof(Small), sizeof(Small));
    Ph.p_type = Small.p_type;
    Ph.p_flags = Small.p_flags;
    Ph.p_offset = Small.p_offset;
    Ph.p_vaddr = Small.p_vaddr;
    Ph.p_paddr = Small.p_paddr;
    Ph.p_filesz = Small.p_filesz;
    Ph.p_memsz = Small.p_memsz;
    Ph.p_align = Small.p_align;
  } else {
    std::memcpy(&Ph, File.data() + Header.PhOffset + Index * sizeof(Ph), sizeof(Ph));
  }
  return Ph;
}

// AllowLow accepts ELFCLASS32 / EM_386 images, which are placed at guest addresses below 4 GiB.
const char* ValidateElf(std::span<const uint8_t> File, bool AllowFixed, bool AllowLow, ElfLayout& Layout) {
  if (File.size() < EI_NIDENT || File.size() > MaxElfSize) {
    return "Invalid ELF file size.";
  }
  ElfHeaderView Header {};
  if (!ReadHeader(File, Header)) return "Invalid ELF file size.";
  const bool Is32 = Header.Class == ELFCLASS32;
  if (Is32 && !AllowLow) return AllowFixed ? "Expected a little-endian x86-64 executable ELF." :
                                             "Expected a little-endian x86-64 position-independent ELF.";
  const size_t PhSize = Is32 ? sizeof(Elf32_Phdr) : sizeof(Elf64_Phdr);
  const size_t DynSize = Is32 ? sizeof(Elf32_Dyn) : sizeof(Elf64_Dyn);
  if (Header.Data != ELFDATA2LSB || Header.IdentVersion != EV_CURRENT || Header.Version != EV_CURRENT ||
      Header.Machine != (Is32 ? EM_386 : EM_X86_64) ||
      (Header.Type != ET_DYN && !(AllowFixed && Header.Type == ET_EXEC)) ||
      Header.HeaderSize != (Is32 ? sizeof(Elf32_Ehdr) : sizeof(Elf64_Ehdr))) {
    return AllowFixed ? "Expected a little-endian x86-64 executable ELF." :
                        "Expected a little-endian x86-64 position-independent ELF.";
  }

  if (Header.PhEntrySize != PhSize || Header.PhCount == 0 || Header.PhOffset > File.size() ||
      Header.PhCount > (File.size() - Header.PhOffset) / PhSize) {
    return "Invalid ELF program headers.";
  }

  auto& Image = Layout.Image;
  Image.Is32 = Is32;
  Layout.Fixed = Header.Type == ET_EXEC;
  // A 32-bit image is placed at guest addresses with a page-granular table, whatever its type.
  const bool Paged = Layout.Fixed || Is32;
  const auto Limit = Is32 ? CompatTaskSize : Layout.Fixed ? GuestMemoryView::WindowEnd : MaxPieSpan;
  bool EntryIsExecutable {};
  std::optional<Elf64_Phdr> DynamicSegment;
  for (size_t Index = 0; Index < Header.PhCount; ++Index) {
    const auto Ph = ReadProgramHeader(File, Header, Index);
    if (Ph.p_type == PT_INTERP) {
      if (!Image.Interpreter.empty() || Ph.p_filesz < 2 || Ph.p_filesz > 256 ||
          Ph.p_offset > File.size() || Ph.p_filesz > File.size() - Ph.p_offset) {
        return "Invalid ELF interpreter entry.";
      }
      const char* Path = reinterpret_cast<const char*>(File.data() + Ph.p_offset);
      if (Path[0] != '/' || std::memchr(Path, 0, Ph.p_filesz) != Path + Ph.p_filesz - 1) {
        return "Invalid ELF interpreter path.";
      }
      Image.Interpreter.assign(Path, Ph.p_filesz - 1);
    }
    if (Ph.p_type == PT_DYNAMIC) {
      if (DynamicSegment) return "Multiple ELF dynamic tables.";
      DynamicSegment = Ph;
    }
    if (Ph.p_type != PT_LOAD || (!Ph.p_filesz && !Ph.p_memsz)) continue;
    if (Image.SegmentCount == Image.Segments.size() || Ph.p_filesz > Ph.p_memsz ||
        Ph.p_offset > File.size() || Ph.p_filesz > File.size() - Ph.p_offset ||
        Ph.p_vaddr >= Limit || Ph.p_memsz > Limit - Ph.p_vaddr ||
        (Ph.p_align > 1 && (!std::has_single_bit(Ph.p_align) || Ph.p_vaddr % Ph.p_align != Ph.p_offset % Ph.p_align)) ||
        (!Paged && Ph.p_align > PageSize)) {
      return "Invalid or unsupported ELF load segment.";
    }
    if (Paged && ((Layout.Fixed && Ph.p_vaddr < PageSize) || Ph.p_vaddr % PageSize != Ph.p_offset % PageSize)) {
      return "Fixed ELF segment violates low-window placement or page alignment.";
    }

    const auto End = Ph.p_vaddr + Ph.p_memsz;
    for (const auto& Other : Image.GetSegments()) {
      const auto OtherEnd = Other.Start + Other.Size;
      if (Paged ? PageDown(Ph.p_vaddr) < PageUp(OtherEnd) && PageDown(Other.Start) < PageUp(End) :
                  Ph.p_vaddr < OtherEnd && Other.Start < End) {
        return "Overlapping ELF load segments.";
      }
    }
    if ((Ph.p_flags & PF_X) && Header.Entry >= Ph.p_vaddr && Header.Entry - Ph.p_vaddr < Ph.p_filesz) {
      EntryIsExecutable = true;
    }
    const auto TableBytes = size_t {Header.PhCount} * PhSize;
    if (Header.PhOffset >= Ph.p_offset && Header.PhOffset - Ph.p_offset <= Ph.p_filesz &&
        TableBytes <= Ph.p_filesz - (Header.PhOffset - Ph.p_offset)) {
      Layout.ProgramHeaders = Ph.p_vaddr + (Header.PhOffset - Ph.p_offset);
    }
    Layout.End = std::max(Layout.End, End);
    Image.Segments[Image.SegmentCount++] = {Ph.p_vaddr, Ph.p_memsz, Ph.p_flags, Ph.p_offset, Ph.p_filesz};
  }

  if (!EntryIsExecutable) return "ELF entry point is outside executable file data.";
  if (!Image.Interpreter.empty() && (!Layout.ProgramHeaders || !DynamicSegment)) {
    return "Dynamic ELF must map its program headers and dynamic table.";
  }

  if (DynamicSegment) {
    const auto& Dynamic = *DynamicSegment;
    const auto Loads = Image.GetSegments();
    const auto Load = std::find_if(Loads.begin(), Loads.end(), [&](const Segment& Seg) {
      if (Dynamic.p_vaddr < Seg.Start) return false;
      const auto Offset = Dynamic.p_vaddr - Seg.Start;
      return Offset <= Seg.FileSize && Dynamic.p_filesz <= Seg.FileSize - Offset;
    });
    if (Load == Loads.end() || Dynamic.p_filesz < DynSize || Dynamic.p_filesz % DynSize) {
      return "ELF dynamic table is outside the file-backed image.";
    }
    const auto Offset = Load->Offset + (Dynamic.p_vaddr - Load->Start);
    if (Layout.Fixed && (Dynamic.p_offset != Offset || Dynamic.p_filesz > Dynamic.p_memsz)) {
      return "Invalid fixed ELF dynamic table location.";
    }
    const auto* Table = File.data() + Offset;
    bool HasStringTable = false;
    bool Terminated = false;
    for (size_t Offset = 0; Offset < Dynamic.p_filesz; Offset += DynSize) {
      int64_t Tag {};
      if (Is32) {
        Elf32_Dyn Entry {};
        std::memcpy(&Entry, Table + Offset, sizeof(Entry));
        Tag = Entry.d_tag;
      } else {
        Elf64_Dyn Entry {};
        std::memcpy(&Entry, Table + Offset, sizeof(Entry));
        Tag = Entry.d_tag;
      }
      if (Tag == DT_NULL) {
        Terminated = true;
        break;
      }
      HasStringTable |= Tag == DT_STRTAB;
    }
    if (!Terminated || (!Image.Interpreter.empty() && !HasStringTable)) {
      return "Invalid ELF dynamic table. Recopy the binary from the original archive.";
    }
  }
  Image.Entry = Header.Entry;
  Image.ProgramHeaderCount = Header.PhCount;
  return nullptr;
}

const char* PlacePie(std::span<const uint8_t> File, ElfLayout& Layout) {
  auto& Image = Layout.Image;
  // Reserve a zeroed page beyond the image for the decoder's lookahead.
  const auto AllocationSize = PageUp(Layout.End) + PageSize;
  Image.Storage.reset(static_cast<uint8_t*>(std::aligned_alloc(PageSize, AllocationSize)));
  if (!Image.Storage) return "Could not allocate guest memory.";
  std::memset(Image.Storage.get(), 0, AllocationSize);
  const auto Base = reinterpret_cast<uint64_t>(Image.Storage.get());
  for (size_t Index = 0; Index < Image.SegmentCount; ++Index) {
    auto& Seg = Image.Segments[Index];
    std::memcpy(Image.Storage.get() + Seg.Start, File.data() + Seg.Offset, Seg.FileSize);
    Seg.Start += Base;
  }
  Image.Entry += Base;
  Image.Base = Base;
  return nullptr;
}

// Maps the segments into View at guest addresses (Bias added to every address). A segment that does not fit leaves View
// as it was.
const char* PlaceFixed(std::span<const uint8_t> File, const std::shared_ptr<GuestMemoryView>& View, ElfLayout& Layout,
                       uint64_t Bias) {
  auto& Image = Layout.Image;
  std::vector<std::pair<uint64_t, uint64_t>> Mapped;
  const auto Fail = [&](const char* Error) {
    for (const auto& [Start, Size] : Mapped) View->Unmap(Start, Size);
    return Error;
  };
  for (const auto& Seg : Image.GetSegments()) {
    const auto Address = Seg.Start + Bias;
    const auto Start = PageDown(Address);
    const auto Size = PageUp(Address + Seg.Size) - Start;
    if (!View->MapPrivate(Start, Size, PF_W)) return Fail("Could not reserve fixed ELF memory.");
    Mapped.emplace_back(Start, Size);
    if (Seg.FileSize) {
      const auto Prefix = Address - Start;
      const auto Offset = Seg.Offset - Prefix;
      const auto Bytes = Seg.FileSize == Seg.Size ? std::min<uint64_t>(Size, File.size() - Offset) : Prefix + Seg.FileSize;
      if (!View->Commit(Start, Bytes)) return Fail("Could not commit fixed ELF memory.");
      auto* Host = View->Translate(Start, Bytes, PF_W);
      if (!Host) return Fail("Could not access fixed ELF memory.");
      std::memcpy(Host, File.data() + Offset, Bytes);
    }
    // Arena commitment zeroes pages, including the bytes following mixed file/BSS pages.
    if (!View->Protect(Start, Size, Seg.Flags & (PF_R | PF_W | PF_X))) return Fail("Could not protect fixed ELF memory.");
  }
  for (auto& Seg : std::span {Image.Segments}.first(Image.SegmentCount)) Seg.Start += Bias;
  Image.Entry += Bias;
  Image.Base = Bias;
  Image.View = View;
  return nullptr;
}

const char* RegisterPie(ElfLayout& Layout, const std::shared_ptr<GuestMemoryView>& View) {
  auto& Image = Layout.Image;
  const auto Size = PageUp(Layout.End) + PageSize;
  GuestMemoryView::Backing Backing {std::shared_ptr<uint8_t> {std::move(Image.Storage)}, Size};
  constexpr uint8_t Unmapped = 0xff;
  std::vector<uint8_t> Pages(PageUp(Layout.End) / PageSize, Unmapped);
  for (const auto& Segment : Image.GetSegments()) {
    const auto Start = PageDown(Segment.Start - Image.Base) / PageSize;
    const auto End = PageUp(Segment.Start - Image.Base + Segment.Size) / PageSize;
    std::fill(Pages.begin() + Start, Pages.begin() + End, Segment.Flags & (PF_R | PF_W | PF_X));
  }
  std::vector<std::pair<uint64_t, size_t>> Added;
  for (size_t First = 0; First < Pages.size();) {
    const auto Flags = Pages[First];
    auto End = First + 1;
    while (End < Pages.size() && Pages[End] == Flags) ++End;
    if (Flags != Unmapped) {
      const auto Offset = First * PageSize;
      const auto Length = (End - First) * PageSize;
      if (!View->MapIdentity(Backing, Offset, Length, Flags)) {
        for (const auto& [Start, Size] : Added) View->Unmap(Start, Size);
        return "ELF mapping collides with the guest address space.";
      }
      Added.emplace_back(Image.Base + Offset, Length);
    }
    First = End;
  }
  Image.View = View;
  return nullptr;
}

const char* Load(std::span<const uint8_t> File, GuestArena* Arena, ElfImage& Image) {
  ElfLayout Layout;
  if (const auto* Error = ValidateElf(File, Arena != nullptr, Arena != nullptr, Layout)) return Error;
  if (Layout.Image.Is32) {
    // A 32-bit executable stays below 4 GiB: ET_EXEC at its own addresses, ET_DYN at the usual i386 PIE base.
    const uint64_t Bias = Layout.Fixed ? 0 : CompatPieBase;
    if (PageUp(Layout.End) > CompatTaskSize - Bias) return "ELF image does not fit below 4 GiB.";
    if (const auto* Error = PlaceFixed(File, std::make_shared<GuestMemoryView>(*Arena), Layout, Bias)) return Error;
  } else if (Layout.Fixed) {
    if (const auto* Error = PlaceFixed(File, std::make_shared<GuestMemoryView>(*Arena), Layout, 0)) return Error;
  } else {
    if (const auto* Error = PlacePie(File, Layout)) return Error;
    if (Arena) {
      if (const auto* Error = RegisterPie(Layout, std::make_shared<GuestMemoryView>(*Arena))) return Error;
    }
  }
  if (Layout.ProgramHeaders) Layout.Image.ProgramHeaders = Layout.Image.Base + *Layout.ProgramHeaders;
  Image = std::move(Layout.Image);
  return nullptr;
}
} // namespace

const char* LoadElf(std::span<const uint8_t> File, ElfImage& Image) {
  return Load(File, nullptr, Image);
}

const char* PrepareElf(std::span<const uint8_t> File, GuestArena& Arena, ElfImage& Image) {
  return Load(File, &Arena, Image);
}

const char* PrepareElfInterpreter(std::span<const uint8_t> File, const ElfImage& Program, ElfImage& Image) {
  if (!Program.View || &Program == &Image) return "The interpreter requires a separate image in the program view.";
  ElfLayout Layout;
  if (const auto* Error = ValidateElf(File, false, Program.Is32, Layout)) return Error;
  if (!Layout.Image.Interpreter.empty()) return "An ELF interpreter cannot have its own interpreter.";
  if (Layout.Image.Is32 != Program.Is32) return "The ELF interpreter class differs from the program's.";
  if (Program.Is32) {
    // Linux maps a 32-bit interpreter like any library: the highest free range below the mmap area.
    const auto Span = PageUp(Layout.End);
    const auto Bias = Program.View->FindFreeBelow(Span, CompatMmapTop, 0x1000000);
    if (!Bias) return "No guest address range is free for the ELF interpreter.";
    if (const auto* Error = PlaceFixed(File, Program.View, Layout, Bias)) return Error;
  } else {
    if (const auto* Error = PlacePie(File, Layout)) return Error;
    if (const auto* Error = RegisterPie(Layout, Program.View)) return Error;
  }
  if (Layout.ProgramHeaders) Layout.Image.ProgramHeaders = Layout.Image.Base + *Layout.ProgramHeaders;
  Image = std::move(Layout.Image);
  return nullptr;
}
} // namespace Switch2Guest
