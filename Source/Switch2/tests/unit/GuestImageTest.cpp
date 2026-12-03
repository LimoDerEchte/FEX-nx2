// SPDX-License-Identifier: MIT
#include "GuestElf.h"
#include "CheckedGuestMemory.h"
#include "GuestMemoryView.h"
#include "GuestFutex.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sys/mman.h>

using namespace Switch2Guest;

#define CHECK(Expression)                                                        \
  do {                                                                           \
    if (!(Expression)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #Expression);    \
      std::exit(1);                                                              \
    }                                                                            \
  } while (0)

namespace {
constexpr size_t G = GuestArena::Granule, W = GuestMemoryView::WindowEnd;
constexpr uint64_t Text = 2 * G, Data = 20 * G;
constexpr uint8_t RW = PF_R | PF_W;

struct Backend final : ArenaBackend {
  size_t BeforeFailure = SIZE_MAX;

  bool Commit(uint64_t Base, size_t Size) override {
    if (BeforeFailure == 0) return false;
    --BeforeFailure;
    return mprotect(reinterpret_cast<void*>(Base), Size, PROT_READ | PROT_WRITE) == 0;
  }

  bool Decommit(uint64_t Base, size_t Size) override {
    return mprotect(reinterpret_cast<void*>(Base), Size, PROT_NONE) == 0;
  }
};

void CheckMemoryView(GuestArena& Arena, Backend& Backend) {
  using Policy = GuestMemoryView::ForkPolicy;
  GuestMemoryView Parent {Arena};
  CHECK(!Parent.MapPrivate(0, PageSize, RW));
  CHECK(Parent.MapPrivate(PageSize, PageSize, 0)); // only the null page is reserved by the view
  const auto Protected = Parent.Lookup(PageSize);
  CHECK(!Parent.Lookup(0) && Protected && Protected->Flags == 0);
  CHECK(Parent.Commit(PageSize, PageSize) && !Parent.Translate(PageSize, 1, PF_R));
  CHECK(Parent.Unmap(PageSize, PageSize));
  CHECK(!Parent.MapPrivate(Text + 1, PageSize, RW));
  CHECK(!Parent.MapPrivate(Text, PageSize - 1, RW));
  CHECK(!Parent.MapPrivate(W - PageSize, 2 * PageSize, RW));
  CHECK(!Parent.MapPrivate(UINT64_MAX - PageSize + 1, 2 * PageSize, RW));
  CHECK(Parent.MapPrivate(Text, 3 * PageSize, RW));
  CHECK(!Parent.MapPrivate(Text + PageSize, PageSize, PF_R));
  const auto Lazy = Parent.Lookup(Text + 1);
  CHECK(Lazy && Lazy->Start == Text && Lazy->End == Text + 3 * PageSize && Lazy->Flags == RW);
  CHECK(!Parent.Translate(Text, 1, PF_R) && Arena.Committed() == 0);
  CHECK(Parent.Commit(Text, 2 * PageSize));
  auto* Bytes = Parent.Translate(Text, 2 * PageSize, RW);
  CHECK(Bytes && Bytes[0] == 0);
  Bytes[0] = 7;
  Bytes[PageSize] = 13;
  CHECK(!Parent.Translate(Text + 2 * PageSize - 1, 2, PF_R));
  CHECK(!Parent.Translate(Text, UINT64_MAX, PF_R));
  CHECK(!Parent.Translate(Text, 0, PF_R));
  CHECK(!Parent.Translate(Text, 1, PF_X));
  CHECK(Parent.Reverse(reinterpret_cast<uint64_t>(Bytes) + 1) == Text + 1);
  CHECK(!Parent.Translate(reinterpret_cast<uint64_t>(Bytes), 1, PF_R));

  CHECK(Parent.MapPrivate(Data, PageSize, RW, Policy::Wipe));
  CHECK(Parent.MapPrivate(Data + PageSize, PageSize, RW, Policy::DontFork));
  CHECK(Parent.Commit(Data, PageSize) && Parent.Commit(Data + PageSize, PageSize));
  *Parent.Translate(Data, 1, RW) = 19;
  *Parent.Translate(Data + PageSize, 1, RW) = 23;
  auto Shared = GuestMemoryView::Backing::Reserve(Arena, 2 * PageSize);
  CHECK(Shared.Storage);
  CHECK(Parent.MapShared(Text + 3 * PageSize, PageSize, RW, Shared, PageSize));
  CHECK(Parent.MapShared(Data + 2 * PageSize, PageSize, PF_R, Shared, PageSize));
  CHECK(!Parent.MapShared(Data + 3 * PageSize, PageSize, PF_R, Shared, 2 * PageSize));
  CHECK(Parent.Commit(Text + 3 * PageSize, PageSize));
  auto* SharedByte = Parent.Translate(Text + 3 * PageSize, 1, PF_W);
  CHECK(SharedByte);
  *SharedByte = 29;
  CHECK(!Parent.Reverse(reinterpret_cast<uint64_t>(SharedByte))); // two aliases in this mm

  const auto Identity = GuestMemoryView::Backing::Reserve(Arena, PageSize);
  CHECK(Identity.Storage && Parent.MapIdentity(Identity, 0, PageSize, RW));
  CHECK(Parent.Commit(Identity.Base(), PageSize));
  auto* Ident = Parent.Translate(Identity.Base(), 1, PF_W);
  CHECK(Ident == Identity.Storage.get());
  *Ident = 31;

  CHECK(Parent.MapPrivate(Data + G, PageSize, RW) && Parent.Commit(Data + G, PageSize));
  const auto Before = Arena.Committed();
  Backend.BeforeFailure = 1; // copy one private run before failing the next
  CHECK(!Parent.ForkChild());
  CHECK(Arena.Committed() == Before && *Bytes == 7);
  Backend.BeforeFailure = SIZE_MAX;
  const auto Child = Parent.ForkChild();
  CHECK(Child);
  auto* ChildBytes = Child->Translate(Text, 2 * PageSize, RW);
  CHECK(ChildBytes && ChildBytes != Bytes && ChildBytes[0] == 7 && ChildBytes[PageSize] == 13);
  CHECK(!Child->Translate(reinterpret_cast<uint64_t>(Bytes), 1, PF_R));
  CHECK(!Parent.Translate(reinterpret_cast<uint64_t>(ChildBytes), 1, PF_R));
  std::printf("guest %#llx maps to parent %p and child %p\n", static_cast<unsigned long long>(Text),
              static_cast<void*>(Bytes), static_cast<void*>(ChildBytes));
  ChildBytes[0] = 37;
  CHECK(*Bytes == 7);
  CHECK(!Child->Translate(Text + 2 * PageSize, 1, PF_R));
  CHECK(Child->Commit(Text + 2 * PageSize, PageSize));
  CHECK(*Child->Translate(Text + 2 * PageSize, 1, PF_R) == 0);
  CHECK(!Child->Translate(Data, 1, PF_R) && Child->Commit(Data, PageSize));
  CHECK(*Child->Translate(Data, 1, PF_R) == 0 && *Parent.Translate(Data, 1, PF_R) == 19);
  CHECK(!Child->Commit(Data + PageSize, PageSize));

  auto* ChildIdent = Child->Translate(Identity.Base(), 1, PF_R);
  CHECK(ChildIdent && ChildIdent != Ident && *ChildIdent == 31);

  const auto Alias = Data + 2 * PageSize;
  CHECK(Child->Translate(Alias, 1, PF_R) == SharedByte && !Child->Translate(Alias, 1, PF_W));
  CHECK(Parent.Protect(Text + 3 * PageSize, PageSize, PF_R));
  CHECK(Child->Translate(Text + 3 * PageSize, 1, PF_W) == SharedByte);
  *SharedByte = 41;
  CHECK(*Parent.Translate(Alias, 1, PF_R) == 41);
  auto Key = Child->SharedAt(Alias + 4);
  CHECK(Key && Key->Storage == Shared.Storage && Key->Offset == PageSize + 4);
  const auto OtherAlias = Text + 3 * PageSize;
  const auto Wait = MakeSharedFutexKey(Key->Storage, Key->Offset);
  {
    const auto OtherKey = Parent.SharedAt(OtherAlias + 4);
    const auto DifferentWord = Parent.SharedAt(OtherAlias + 8);
    CHECK(OtherKey && Wait == MakeSharedFutexKey(OtherKey->Storage, OtherKey->Offset));
    CHECK(DifferentWord && Wait != MakeSharedFutexKey(DifferentWord->Storage, DifferentWord->Offset));
  }
  CHECK(Wait != MakeFutexKey(Alias + 4, 1));
  CHECK(Child->Unmap(Alias, PageSize));
  CHECK(Child->MapPrivate(Alias, PageSize, RW) && Child->Commit(Alias, PageSize));
  CHECK(!Child->SharedAt(Alias + 4));
  CHECK(*Child->Translate(Alias, 1, PF_R) == 0 && *Parent.Translate(Alias, 1, PF_R) == 41);
  CHECK(Child->Reverse(reinterpret_cast<uint64_t>(SharedByte)) == Text + 3 * PageSize);

  CHECK(Parent.Protect(Text + PageSize, PageSize, PF_R));
  CHECK(Parent.Translate(Text, 2 * PageSize, PF_R) == Bytes);
  CHECK(!Parent.Translate(Text, 2 * PageSize, PF_W));
  CHECK(!Parent.Protect(Text - PageSize, 2 * PageSize, 0));
  CHECK(Parent.Translate(Text, 1, PF_W) == Bytes);
  CHECK(Parent.Unmap(Text + PageSize, PageSize));
  CHECK(!Parent.Translate(Text, 2 * PageSize, PF_R));
  CHECK(Parent.Translate(Text, 1, PF_R) == Bytes);
  CHECK(Parent.MapPrivate(Text + PageSize, PageSize, RW) && Parent.Commit(Text + PageSize, PageSize));
  CHECK(Bytes[PageSize] == 0 && ChildBytes[PageSize] == 13);

  const std::weak_ptr<void> Owner = Shared.Storage;
  Shared = {};
  CHECK(Parent.Unmap(Alias, PageSize) && Parent.Unmap(Text + 3 * PageSize, PageSize));
  CHECK(Child->Unmap(Text + 3 * PageSize, PageSize));
  CHECK(!Owner.expired());
  Key.reset();
  CHECK(Owner.expired());
  CHECK(Wait.Backing.expired());
}

struct FixedFile {
  static constexpr uint64_t DataStart = Data + 0x123;
  Elf64_Ehdr Header {};
  std::array<Elf64_Phdr, 4> Loads {};
  std::vector<uint8_t> Bytes;

  FixedFile() : Bytes(3 * PageSize, 0xa5) {
    std::memcpy(Header.e_ident, ELFMAG, SELFMAG);
    Header.e_ident[EI_CLASS] = ELFCLASS64;
    Header.e_ident[EI_DATA] = ELFDATA2LSB;
    Header.e_ident[EI_VERSION] = Header.e_version = EV_CURRENT;
    Header.e_ehsize = sizeof(Header);
    Header.e_machine = EM_X86_64;
    Header.e_type = ET_EXEC;
    Header.e_entry = Text + 0x200;
    Header.e_phoff = sizeof(Header);
    Header.e_phnum = 2;
    Header.e_phentsize = sizeof(Elf64_Phdr);
    Loads[0] = {PT_LOAD, PF_R | PF_X, 0, Text, 0, 0x300, 0x300, G};
    Loads[1] = {PT_LOAD, RW, PageSize + (DataStart - Data), DataStart, 0, 4, 2 * PageSize, PageSize};
  }

  std::span<const uint8_t> File() {
    std::memcpy(Bytes.data(), &Header, sizeof(Header));
    std::memcpy(Bytes.data() + sizeof(Header), Loads.data(), sizeof(Loads));
    return Bytes;
  }
};

void CheckFixedElf(GuestArena& Arena, Backend& Backend) {
  FixedFile Source;
  ElfImage Image;
  CHECK(LoadElf(Source.File(), Image));
  CHECK(!PrepareElf(Source.File(), Arena, Image));
  CHECK(Image.View && !Image.Storage && Image.Base == 0 && Image.Entry == Source.Header.e_entry);
  CHECK(Image.ProgramHeaders == Text + sizeof(Elf64_Ehdr) && Image.ProgramHeaderCount == 2);
  CHECK(Image.GetSegments()[1].Start == FixedFile::DataStart);
  auto* Entry = Image.View->Translate(Image.Entry, 1, PF_X);
  CHECK(Entry && *Entry == 0xa5 && !Image.View->Translate(Image.Entry, 1, PF_W));
  CHECK(!Image.View->Translate(Text + PageSize, 1, PF_R));
  CHECK(!Image.View->Translate(Data + PageSize, 1, PF_R));
  CHECK(Image.View->Commit(Data + PageSize, PageSize));
  auto* Bytes = Image.View->Translate(Data, 2 * PageSize, RW);
  CHECK(Bytes && Bytes[0] == 0xa5 && Bytes[0x126] == 0xa5 && Bytes[0x127] == 0 && Bytes[PageSize] == 0);

  const auto Previous = Image.View;
  const auto Before = Arena.Committed();
  Backend.BeforeFailure = 1;
  CHECK(PrepareElf(Source.File(), Arena, Image));
  CHECK(Image.View == Previous && Arena.Committed() == Before);
  Backend.BeforeFailure = SIZE_MAX;
  const auto FreeWindow = Arena.Reserve(W, G);
  CHECK(FreeWindow == Arena.BaseAddress() + W && Arena.Release(FreeWindow, W));

  const auto Rejected = [&](FixedFile File) {
    CHECK(PrepareElf(File.File(), Arena, Image));
    CHECK(Image.View == Previous && Arena.Committed() == Before);
  };
  auto Bad = Source;
  Bad.Header.e_entry = FixedFile::DataStart;
  Rejected(Bad);
  Bad = Source;
  Bad.Header.e_phoff = UINT64_MAX;
  // File() writes the actual table in-bounds regardless of the corrupt header.
  Rejected(Bad);
  Bad = Source;
  Bad.Header.e_phnum = 1000;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[0].p_align = 3;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_offset += 1;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_vaddr = W;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_vaddr = UINT64_MAX - 0xff;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[0].p_vaddr = 0;
  Bad.Header.e_entry = 0x200;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_vaddr = Text + 0x123;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_filesz = 4 * PageSize;
  Rejected(Bad);
  Bad = Source;
  Bad.Loads[1].p_filesz = 2 * PageSize;
  Bad.Loads[1].p_memsz = 3 * PageSize;
  Rejected(Bad);

  FixedFile Dynamic = Source;
  Dynamic.Header.e_phnum = Dynamic.Loads.size();
  constexpr char Interp[] = "/lib64/ld-linux-x86-64.so.2";
  constexpr size_t InterpOffset = 0x280, DynamicOffset = 0x240;
  Dynamic.Loads[2] = {PT_INTERP, PF_R, InterpOffset, Text + InterpOffset, 0, sizeof(Interp), sizeof(Interp), 1};
  constexpr Elf64_Dyn Dyn[] = {{DT_STRTAB, {Text + 0x2c0}}, {DT_NULL, {0}}};
  Dynamic.Loads[3] = {PT_DYNAMIC, PF_R, DynamicOffset, Text + DynamicOffset, 0, sizeof(Dyn), sizeof(Dyn), 8};
  std::memcpy(Dynamic.Bytes.data() + InterpOffset, Interp, sizeof(Interp));
  std::memcpy(Dynamic.Bytes.data() + DynamicOffset, Dyn, sizeof(Dyn));
  ElfImage Prepared;
  CHECK(!PrepareElf(Dynamic.File(), Arena, Prepared) && Prepared.Interpreter == Interp);
  FixedFile Pie;
  Pie.Header.e_type = ET_DYN;
  Pie.Loads[0].p_align = PageSize;
  Pie.Loads[1].p_vaddr -= Data - 4 * G;
  ElfImage Interpreter;
  CHECK(!PrepareElfInterpreter(Pie.File(), Prepared, Interpreter));
  auto View = Interpreter.View;
  const auto ProgramEntry = Prepared.Entry;
  const auto InterpreterEntry = Interpreter.Entry;
  CHECK(View == Prepared.View && Interpreter.Base && InterpreterEntry != ProgramEntry);
  CHECK(*View->Translate(ProgramEntry, 1, PF_X) == 0xa5);
  CHECK(*View->Translate(InterpreterEntry, 1, PF_X) == 0xa5);
  CHECK(!View->Translate(InterpreterEntry, 1, PF_W));
  CHECK(!View->Translate(Interpreter.Base + Text + PageSize, 1, PF_R));
  CHECK(PrepareElfInterpreter(Source.File(), Prepared, Interpreter));
  CHECK(Interpreter.Entry == InterpreterEntry && Interpreter.View == View);
  Prepared = {};
  Interpreter = {};
  CHECK(*View->Translate(ProgramEntry, 1, PF_X) == 0xa5);
  CHECK(*View->Translate(InterpreterEntry, 1, PF_X) == 0xa5);
  View.reset();
  Bad = Dynamic;
  Bad.Bytes[InterpOffset + sizeof(Interp) - 1] = 'x';
  Rejected(Bad);
  Bad = Dynamic;
  Bad.Loads[3].p_vaddr = Data;
  Rejected(Bad);
  Bad = Dynamic;
  Bad.Loads[3].p_filesz = sizeof(Elf64_Dyn); // DT_NULL is outside the table
  Rejected(Bad);
  Bad = Dynamic;
  Bad.Loads[3].p_offset += sizeof(Elf64_Dyn);
  Rejected(Bad);
}


// An i386 ELF: Elf32 structures (the program header fields are ordered differently), placed below 4 GiB.
struct Elf32File {
  static constexpr uint32_t Code = 0x08048000, DataAddress = 0x0804b123;
  Elf32_Ehdr Header {};
  std::array<Elf32_Phdr, 4> Loads {};
  std::vector<uint8_t> Bytes;

  explicit Elf32File(uint16_t Type = ET_EXEC) : Bytes(3 * PageSize, 0xa5) {
    std::memcpy(Header.e_ident, ELFMAG, SELFMAG);
    Header.e_ident[EI_CLASS] = ELFCLASS32;
    Header.e_ident[EI_DATA] = ELFDATA2LSB;
    Header.e_ident[EI_VERSION] = Header.e_version = EV_CURRENT;
    Header.e_ehsize = sizeof(Header);
    Header.e_machine = EM_386;
    Header.e_type = Type;
    Header.e_phoff = sizeof(Header);
    Header.e_phnum = 2;
    Header.e_phentsize = sizeof(Elf32_Phdr);
    // A PIE and an interpreter start at address 0; an executable has its own addresses.
    const uint32_t Start = Type == ET_EXEC ? Code : 0;
    Header.e_entry = Start + 0x200;
    Loads[0] = {PT_LOAD, 0, Start, Start, 0x300, 0x300, PF_R | PF_X, PageSize};
    Loads[1] = {PT_LOAD, PageSize + 0x123, Start + 0x3123, Start + 0x3123, 4, 2 * PageSize, RW, PageSize};
  }

  std::span<const uint8_t> File() {
    std::memcpy(Bytes.data(), &Header, sizeof(Header));
    std::memcpy(Bytes.data() + sizeof(Header), Loads.data(), sizeof(Loads));
    return Bytes;
  }
  // Adds PT_INTERP and PT_DYNAMIC (a dynamic i386 program).
  void MakeDynamic(const char* Interpreter) {
    constexpr uint32_t InterpOffset = 0x280, DynamicOffset = 0x240, StrOffset = 0x2c0;
    const uint32_t Start = Header.e_type == ET_EXEC ? Code : 0;
    Header.e_phnum = 4;
    Loads[2] = {PT_INTERP, InterpOffset, Start + InterpOffset, Start + InterpOffset, static_cast<uint32_t>(std::strlen(Interpreter) + 1),
                static_cast<uint32_t>(std::strlen(Interpreter) + 1), PF_R, 1};
    const Elf32_Dyn Dyn[] = {{DT_STRTAB, {Start + StrOffset}}, {DT_NULL, {0}}};
    Loads[3] = {PT_DYNAMIC, DynamicOffset, Start + DynamicOffset, Start + DynamicOffset, static_cast<uint32_t>(sizeof(Dyn)), static_cast<uint32_t>(sizeof(Dyn)), PF_R, 4};
    std::memcpy(Bytes.data() + InterpOffset, Interpreter, std::strlen(Interpreter) + 1);
    std::memcpy(Bytes.data() + DynamicOffset, Dyn, sizeof(Dyn));
  }
};

void CheckElf32(GuestArena& Arena) {
  Elf32File Exec;
  ElfImage Legacy, Image;
  // The legacy loader (no arena) is x86-64 only.
  CHECK(LoadElf(Exec.File(), Legacy));
  CHECK(!PrepareElf(Exec.File(), Arena, Image));
  CHECK(Image.Is32 && Image.View && !Image.Storage && Image.Base == 0 && Image.Entry == Exec.Header.e_entry);
  CHECK(Image.ProgramHeaders == Elf32File::Code + sizeof(Elf32_Ehdr) && Image.ProgramHeaderCount == 2);
  CHECK(Image.GetSegments().size() == 2 && Image.GetSegments()[1].Start == Elf32File::DataAddress);
  auto* Entry = Image.View->Translate(Image.Entry, 1, PF_X);
  CHECK(Entry && *Entry == 0xa5 && !Image.View->Translate(Image.Entry, 1, PF_W));
  CHECK(!Image.View->Translate(Elf32File::DataAddress - 0x123 + PageSize, 1, PF_R)); // the second data page is not committed yet
  CHECK(Image.View->Commit(Elf32File::DataAddress - 0x123 + PageSize, PageSize));
  CHECK(*Image.View->Translate(Elf32File::DataAddress, 1, RW) == 0xa5);
  CHECK(*Image.View->Translate(Elf32File::DataAddress + 4, 1, RW) == 0); // bss after the file bytes
  Image = {};

  const auto Rejected = [&](Elf32File File) {
    ElfImage Out;
    CHECK(PrepareElf(File.File(), Arena, Out));
    CHECK(!Out.View);
  };
  auto Bad = Exec;
  Bad.Header.e_machine = EM_X86_64; // class 32 with the 64-bit machine
  Rejected(Bad);
  Bad = Exec;
  Bad.Header.e_phentsize = sizeof(Elf64_Phdr);
  Rejected(Bad);
  Bad = Exec;
  Bad.Header.e_ehsize = sizeof(Elf64_Ehdr);
  Rejected(Bad);
  Bad = Exec;
  Bad.Loads[1].p_vaddr = static_cast<uint32_t>(CompatTaskSize - PageSize + 0x123); // memsz runs past TASK_SIZE
  Rejected(Bad);
  Bad = Exec;
  Bad.Loads[0].p_vaddr = 0x123; // below the first page and not congruent to its file offset
  Rejected(Bad);
  Bad = Exec;
  Bad.Loads[1].p_vaddr = Elf32File::Code + 0x100; // overlaps the first segment's page
  Rejected(Bad);
  Bad = Exec;
  Bad.Header.e_entry = Elf32File::DataAddress; // not in an executable segment
  Rejected(Bad);
  Bad = Exec;
  Bad.Header.e_phoff = 0xffffffff;
  Rejected(Bad);
  Bad = Exec;
  Bad.Header.e_type = ET_REL;
  Rejected(Bad);

  // A dynamic executable and its interpreter, both ET_DYN: the program at the i386 PIE base, the interpreter top-down.
  constexpr char Interp[] = "/lib/ld-linux.so.2";
  Elf32File Pie {ET_DYN};
  Pie.MakeDynamic(Interp);
  ElfImage Program;
  CHECK(!PrepareElf(Pie.File(), Arena, Program));
  CHECK(Program.Is32 && Program.Interpreter == Interp && Program.Base == CompatPieBase);
  CHECK(Program.Entry == CompatPieBase + Pie.Header.e_entry && Program.ProgramHeaders == CompatPieBase + sizeof(Elf32_Ehdr));
  CHECK(Program.GetSegments()[0].Start == CompatPieBase && Program.ProgramHeaderCount == 4);
  CHECK(*Program.View->Translate(Program.Entry, 1, PF_X) == 0xa5);
  Elf32File Loader {ET_DYN};
  ElfImage Interpreter;
  CHECK(!PrepareElfInterpreter(Loader.File(), Program, Interpreter));
  CHECK(Interpreter.Is32 && Interpreter.View == Program.View && Interpreter.Base && Interpreter.Base < CompatMmapTop);
  CHECK(Interpreter.Base % PageSize == 0 && Interpreter.Entry == Interpreter.Base + Loader.Header.e_entry);
  CHECK(*Program.View->Translate(Interpreter.Entry, 1, PF_X) == 0xa5);
  CHECK(Interpreter.Base + 0x6000 <= CompatMmapTop);
  // The next range placed there goes below the first interpreter, and a program that is still mapped keeps its bytes.
  ElfImage Second;
  CHECK(!PrepareElfInterpreter(Loader.File(), Program, Second));
  CHECK(Second.Base + 0x6000 <= Interpreter.Base && *Program.View->Translate(Interpreter.Entry, 1, PF_X) == 0xa5);
  CHECK(*Program.View->Translate(Program.Entry, 1, PF_X) == 0xa5);

  // The classes must agree: a 32-bit interpreter cannot serve a 64-bit program and the reverse.
  FixedFile Source64;
  ElfImage Program64;
  CHECK(!PrepareElf(Source64.File(), Arena, Program64));
  const auto Mapped = Program64.View;
  ElfImage Wrong;
  CHECK(PrepareElfInterpreter(Loader.File(), Program64, Wrong) && !Wrong.View);
  FixedFile Pie64;
  Pie64.Header.e_type = ET_DYN;
  Pie64.Loads[0].p_align = PageSize;
  Pie64.Loads[1].p_vaddr -= Data - 4 * G;
  CHECK(PrepareElfInterpreter(Pie64.File(), Program, Wrong) && !Wrong.View);
  CHECK(Program64.View == Mapped);

  // FindFreeBelow skips mappings and respects the floor.
  GuestMemoryView View {Arena};
  CHECK(View.FindFreeBelow(2 * PageSize, 0x10000000, 0x1000) == 0x10000000 - 2 * PageSize);
  CHECK(View.MapPrivate(0x0fff0000, 0x10000, RW));
  CHECK(View.FindFreeBelow(2 * PageSize, 0x10000000, 0x1000) == 0x0fff0000 - 2 * PageSize);
  CHECK(View.MapPrivate(0x0ffee000, PageSize, RW));
  CHECK(View.FindFreeBelow(2 * PageSize, 0x10000000, 0x1000) == 0x0ffec000);
  CHECK(!View.FindFreeBelow(2 * PageSize, 0x10000000, 0x0fff0000));
  CHECK(!View.FindFreeBelow(0x20000000, 0x10000000, 0x1000));
}

// A real i386 binary (the build's hello32 programs): the whole image is placed below 4 GiB and its bytes are the file's.
void CheckRealElf32(GuestArena& Arena, const char* Path) {
  std::ifstream File {Path, std::ios::binary};
  CHECK(File);
  const std::vector<uint8_t> Bytes {std::istreambuf_iterator<char>(File), std::istreambuf_iterator<char>()};
  CHECK(Bytes.size() >= sizeof(Elf32_Ehdr));
  Elf32_Ehdr Header {};
  std::memcpy(&Header, Bytes.data(), sizeof(Header));
  ElfImage Legacy, Image;
  const auto* Error = PrepareElf(Bytes, Arena, Image);
  if (Error) std::fprintf(stderr, "%s: %s\n", Path, Error);
  CHECK(!Error && LoadElf(Bytes, Legacy));
  CHECK(Image.Is32 && Image.View && Image.Base == (Header.e_type == ET_EXEC ? 0 : CompatPieBase));
  CHECK(Image.Entry == Image.Base + Header.e_entry && Image.Entry < CompatTaskSize);
  for (const auto& Seg : Image.GetSegments()) {
    CHECK(Seg.Start + Seg.Size <= CompatTaskSize);
    const auto* Host = Seg.FileSize ? Image.View->Translate(Seg.Start, Seg.FileSize, Seg.Flags & (PF_R | PF_W | PF_X)) : nullptr;
    CHECK(!Seg.FileSize || (Host && std::memcmp(Host, Bytes.data() + Seg.Offset, Seg.FileSize) == 0));
  }
  if (!Image.Interpreter.empty()) {
    // The program's interpreter on this host, when it exists (a Debian i386 libc is staged by the RootFS setup, not here).
    std::ifstream Loader {Image.Interpreter, std::ios::binary};
    if (Loader) {
      const std::vector<uint8_t> Words {std::istreambuf_iterator<char>(Loader), std::istreambuf_iterator<char>()};
      ElfImage Interpreter;
      const auto* LoaderError = PrepareElfInterpreter(Words, Image, Interpreter);
      if (LoaderError) std::fprintf(stderr, "%s: %s\n", Image.Interpreter.c_str(), LoaderError);
      CHECK(!LoaderError && Interpreter.Is32 && Interpreter.View == Image.View && Interpreter.Base < CompatMmapTop);
      CHECK(Image.View->Translate(Interpreter.Entry, 1, PF_X));
    }
  }
  auto Mm = std::make_shared<GuestAddressSpace>(Arena);
  CHECK(Image.View->InstallImage(*Mm));
  CheckedGuestMemory Memory {Mm};
  std::array<uint8_t, 1> Byte {};
  CHECK(Memory.ReadCode(Image.Entry, Byte).Read == 1);
  std::printf("installed i386 %s (guest entry %#llx)\n", Path, static_cast<unsigned long long>(Image.Entry));
}

void CheckImageInstallation(GuestArena& Arena) {
  FixedFile File;
  ElfImage Image;
  CHECK(!PrepareElf(File.File(), Arena, Image));
  const auto Entry = Image.Entry;
  auto Mm = std::make_shared<GuestAddressSpace>(Arena);
  GuestAddressSpace Occupied {Arena};
  Occupied.Register(Text, PageSize, PF_R);
  CHECK(!Image.View->InstallImage(Occupied));
  CHECK(Image.View->Lookup(Entry) && !Occupied.AnyMapped(Data, PageSize));

  CHECK(Image.View->InstallImage(*Mm));
  CHECK(!Image.View->Lookup(Entry));
  Image = {};
  CheckedGuestMemory Memory {Mm};
  std::array<uint8_t, 1> Byte {};
  CHECK(Memory.ReadCode(Entry, Byte).Read == 1 && Byte[0] == 0xa5);
  CHECK(Memory.ResolveAtomic(Data, 4).Host);
  CHECK(Memory.AccessData(Data + PageSize, Byte, false).Status == CheckedGuestMemory::Fault::None && Byte[0] == 0);
}

void CheckRealElf(GuestArena& Arena, const char* Path) {
  std::ifstream File {Path, std::ios::binary};
  CHECK(File);
  const std::vector<uint8_t> Bytes {std::istreambuf_iterator<char>(File), std::istreambuf_iterator<char>()};
  CHECK(Bytes.size() >= sizeof(Elf64_Ehdr));
  Elf64_Ehdr Header {};
  std::memcpy(&Header, Bytes.data(), sizeof(Header));
  ElfImage Legacy, Image;
  const auto* Error = PrepareElf(Bytes, Arena, Image);
  if (Error) std::fprintf(stderr, "%s: %s\n", Path, Error);
  CHECK(!Error);
  if (Header.e_type == ET_EXEC) {
    CHECK(LoadElf(Bytes, Legacy) && Image.View && Image.Entry == Header.e_entry);
    CHECK(Image.View->Translate(Image.Entry, 1, PF_X));
  } else {
    CHECK(!LoadElf(Bytes, Legacy) && Legacy.Storage && !Legacy.View && Image.View);
    CHECK(Image.Entry - Image.Base == Header.e_entry);
    CHECK(Legacy.Entry - Legacy.Base == Header.e_entry);
    CHECK(Image.ProgramHeaders - Image.Base == Legacy.ProgramHeaders - Legacy.Base);
    for (const auto& Seg : Image.GetSegments()) {
      const auto* Host = Seg.FileSize ? Image.View->Translate(Seg.Start, Seg.FileSize, Seg.Flags & (PF_R | PF_W | PF_X)) : nullptr;
      CHECK(!Seg.FileSize || (Host && std::memcmp(Host, Bytes.data() + Seg.Offset, Seg.FileSize) == 0));
    }
  }
  auto Mm = std::make_shared<GuestAddressSpace>(Arena);
  CHECK(Image.View->InstallImage(*Mm));
  CheckedGuestMemory Memory {Mm};
  std::array<uint8_t, 1> Byte {};
  CHECK(Memory.ReadCode(Image.Entry, Byte).Read == 1);
  std::printf("installed %s (guest entry %#llx)\n", Path, static_cast<unsigned long long>(Image.Entry));
}
} // namespace

int main(int Argc, char** Argv) {
  constexpr size_t Size = 3 * W;
  auto* Reservation = mmap(nullptr, Size + G, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  CHECK(Reservation != MAP_FAILED);
  const auto Base = (reinterpret_cast<uint64_t>(Reservation) + G - 1) & ~(G - 1);
  Backend Pages;
  GuestArena Arena {Pages, Base, Size, 12 * G};
  CheckMemoryView(Arena, Pages);
  CHECK(Arena.Committed() == 0);
  CheckFixedElf(Arena, Pages);
  CheckElf32(Arena);
  CHECK(Arena.Committed() == 0);
  CheckImageInstallation(Arena);
  CHECK(Arena.Committed() == 0);
  for (int Index = 1; Index < Argc; ++Index) {
    // An argument named "i386:<path>" is a 32-bit ELF.
    if (std::strncmp(Argv[Index], "i386:", 5) == 0) CheckRealElf32(Arena, Argv[Index] + 5);
    else CheckRealElf(Arena, Argv[Index]);
  }
  CHECK(Arena.Committed() == 0);
  CHECK(munmap(Reservation, Size + G) == 0);
  std::puts("guest address translation and ELF preparation checks passed");
}
