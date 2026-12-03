// SPDX-License-Identifier: MIT
// Host test of the guest vDSO (runtime/vdso/GuestVdso.c; make check-guest-vdso). It maps the embedded image and a
// [vvar] page as the launcher does, starts the system's x86-64 ld.so (or the one given) with AT_SYSINFO_EHDR pointing
// at the image, and runs itself under it (--child): glibc must register the vDSO and its clock calls must read the page.
#include "GuestVdsoData.h"
#include "GuestVdsoImage.h"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dlfcn.h>
#include <elf.h>
#include <fcntl.h>
#include <sys/auxv.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <x86intrin.h>

namespace {
constexpr int64_t Base = 1'000'000'000'000'000'000LL; // 2001: far from the real time the system call gives

uint64_t Ns(const timespec& T) {
  return static_cast<uint64_t>(T.tv_sec) * 1'000'000'000u + T.tv_nsec;
}

// Under ld.so with the guest vDSO: glibc must have registered it, and its calls must read the page.
int Child() {
  const auto Image = getauxval(AT_SYSINFO_EHDR);
  assert(Image && std::memcmp(reinterpret_cast<const void*>(Image), GuestVdsoImage, 64) == 0);
  assert(dlopen("linux-vdso.so.1", RTLD_LAZY | RTLD_NOLOAD)); // glibc registered it (setup_vdso)
  const auto* Header = reinterpret_cast<const Elf64_Ehdr*>(GuestVdsoImage);
  for (int Index = 0; Index < Header->e_phnum; ++Index) {
    assert(!(reinterpret_cast<const Elf64_Phdr*>(GuestVdsoImage + Header->e_phoff)[Index].p_flags & PF_W));
  }
  auto* Data = *reinterpret_cast<VdsoData* const*>(Image + GuestVdsoVvarSlot);
  assert(mprotect(Data, 4096, PROT_READ | PROT_WRITE) == 0);

  // Version 0 (no page yet): the system call.
  timespec Spec {}, Real {};
  assert(clock_gettime(CLOCK_REALTIME, &Spec) == 0);
  syscall(SYS_clock_gettime, CLOCK_REALTIME, &Real);
  assert(Real.tv_sec - Spec.tv_sec <= 1 && Spec.tv_sec > 1'600'000'000);

  Data->TickMultiplier = 1ULL << 32; // one ns per TSC tick
  Data->TickShift = 32;
  const uint64_t Start = __rdtsc();
  Data->MonoAtBase = Start;
  Data->RealtimeBaseNs = Base;
  Data->TaiOffsetNs = 37'000'000'000LL;
  Data->Version = VDSO_DATA_VERSION;

  const uint64_t Before = __rdtsc();
  assert(clock_gettime(CLOCK_MONOTONIC, &Spec) == 0);
  const uint64_t After = __rdtsc();
  assert(Ns(Spec) >= Before && Ns(Spec) <= After);
  assert(clock_gettime(CLOCK_BOOTTIME, &Spec) == 0 && Ns(Spec) >= Before);
  assert(clock_gettime(CLOCK_MONOTONIC_RAW, &Spec) == 0 && Ns(Spec) >= Before);
  assert(clock_gettime(CLOCK_REALTIME, &Spec) == 0);
  const uint64_t RealNow = Ns(Spec);
  assert(RealNow >= Base + (Before - Start) && RealNow <= Base + (__rdtsc() - Start));
  assert(clock_gettime(CLOCK_TAI, &Spec) == 0 && Ns(Spec) >= RealNow + 37'000'000'000ULL);
  assert(clock_gettime(CLOCK_REALTIME_COARSE, &Spec) == 0 && Ns(Spec) % VDSO_COARSE_NS == 0 && Ns(Spec) <= RealNow + VDSO_COARSE_NS);
  assert(clock_gettime(CLOCK_MONOTONIC_COARSE, &Spec) == 0 && Ns(Spec) % VDSO_COARSE_NS == 0);
  timeval Value {};
  assert(gettimeofday(&Value, nullptr) == 0 && Value.tv_sec == static_cast<time_t>(RealNow / 1'000'000'000u) && Value.tv_usec < 1'000'000);
  time_t Out {};
  assert(time(&Out) == Out && Out == static_cast<time_t>(RealNow / 1'000'000'000u));
  // Clocks the page does not serve, and a timezone, are the system call.
  assert(clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &Spec) == 0 && Spec.tv_sec < 1'000'000);
  // glibc answers a timezone itself (zeroes) and asks clock_gettime, so call the vDSO's entry directly.
  using GetTimeOfDay = int (*)(timeval*, struct timezone*);
  void* Vdso = dlopen("linux-vdso.so.1", RTLD_LAZY | RTLD_NOLOAD);
  auto Direct = reinterpret_cast<GetTimeOfDay>(dlvsym(Vdso, "__vdso_gettimeofday", "LINUX_2.6"));
  assert(Direct);
  struct timezone Zone {};
  assert(Direct(&Value, &Zone) == 0 && Value.tv_sec > 1'600'000'000);
  assert(Direct(&Value, nullptr) == 0 && Value.tv_sec >= Base / 1'000'000'000 && Value.tv_sec < 1'100'000'000);
  // A page being changed (odd sequence) is waited out once it is even again.
  Data->Sequence = 2;
  assert(clock_gettime(CLOCK_MONOTONIC, &Spec) == 0);
  return 42;
}

// Maps an ELF (the dynamic loader) at a free address; returns its entry and program headers.
void LoadElf(const char* Path, uint64_t& Phdr, uint64_t& Phnum, uint64_t& Entry) {
  const int File = open(Path, O_RDONLY);
  assert(File >= 0);
  alignas(8) static char Head[4096];
  assert(pread(File, Head, sizeof(Head), 0) > 0);
  const auto* Header = reinterpret_cast<const Elf64_Ehdr*>(Head);
  const auto* Program = reinterpret_cast<const Elf64_Phdr*>(Head + Header->e_phoff);
  uint64_t End = 0;
  for (int Index = 0; Index < Header->e_phnum; ++Index) {
    if (Program[Index].p_type == PT_LOAD) End = std::max<uint64_t>(End, Program[Index].p_vaddr + Program[Index].p_memsz);
  }
  auto* Base = static_cast<char*>(mmap(nullptr, (End + 4095) & ~4095ULL, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
  for (int Index = 0; Index < Header->e_phnum; ++Index) {
    const auto& Segment = Program[Index];
    if (Segment.p_type != PT_LOAD) continue;
    const uint64_t Start = Segment.p_vaddr & ~4095ULL;
    mmap(Base + Start, (Segment.p_vaddr + Segment.p_memsz - Start + 4095) & ~4095ULL, PROT_READ | PROT_WRITE | PROT_EXEC,
         MAP_PRIVATE | MAP_FIXED | MAP_ANONYMOUS, -1, 0);
    assert(pread(File, Base + Segment.p_vaddr, Segment.p_filesz, Segment.p_offset) == static_cast<ssize_t>(Segment.p_filesz));
  }
  close(File);
  Phdr = reinterpret_cast<uint64_t>(Base) + Header->e_phoff;
  Phnum = Header->e_phnum;
  Entry = reinterpret_cast<uint64_t>(Base) + Header->e_entry;
}

// Child process: the image and page as the launcher maps them, then ld.so <library path> <this program> --child.
[[noreturn]] void StartLoader(const char* Loader, const char* LibraryPath, const char* Self) {
  auto* Vvar = static_cast<char*>(mmap(nullptr, 4096, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
  auto* Vdso = static_cast<char*>(mmap(nullptr, sizeof(GuestVdsoImage), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
  std::memcpy(Vdso, GuestVdsoImage, sizeof(GuestVdsoImage));
  const auto Address = reinterpret_cast<uint64_t>(Vvar);
  std::memcpy(Vdso + GuestVdsoVvarSlot, &Address, sizeof(Address));
  mprotect(Vdso, sizeof(GuestVdsoImage), PROT_READ | PROT_EXEC);
  uint64_t Phdr, Phnum, Entry;
  LoadElf(Loader, Phdr, Phnum, Entry);
  auto* Stack = static_cast<char*>(mmap(nullptr, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
  auto* Top = reinterpret_cast<uint64_t*>(Stack + (1 << 20) - 4096);
  auto* Word = Top;
  const char* Arguments[] = {Loader, "--library-path", LibraryPath, Self, "--child"};
  const bool WithPath = LibraryPath && *LibraryPath;
  *Word++ = WithPath ? 5 : 3;
  for (const char* Argument : Arguments) {
    if (!WithPath && (Argument == Arguments[1] || Argument == Arguments[2])) continue;
    *Word++ = reinterpret_cast<uint64_t>(Argument);
  }
  *Word++ = 0;
  *Word++ = 0; // no environment
  const uint64_t Auxv[][2] = {{AT_PHDR, Phdr}, {AT_PHNUM, Phnum}, {AT_PHENT, sizeof(Elf64_Phdr)}, {AT_PAGESZ, 4096},
                              {AT_BASE, 0}, {AT_ENTRY, Entry}, {AT_RANDOM, reinterpret_cast<uint64_t>(Stack)},
                              {AT_UID, getuid()}, {AT_EUID, getuid()}, {AT_GID, getgid()}, {AT_EGID, getgid()},
                              {AT_SECURE, 0}, {AT_SYSINFO_EHDR, reinterpret_cast<uint64_t>(Vdso)}, {AT_NULL, 0}};
  std::memcpy(Word, Auxv, sizeof(Auxv));
  __asm__ volatile("mov %0, %%rsp; xor %%edx, %%edx; jmp *%1" ::"c"(Top), "a"(Entry) : "memory"); // rdx: no atexit function
  __builtin_unreachable();
}
} // namespace

static void CheckCompatImage() {
  Elf32_Ehdr Header {};
  std::memcpy(&Header, GuestVdso32Image, sizeof(Header));
  assert(std::memcmp(Header.e_ident, ELFMAG, SELFMAG) == 0);
  assert(Header.e_ident[EI_CLASS] == ELFCLASS32 && Header.e_machine == EM_386);
  assert(Header.e_phentsize == sizeof(Elf32_Phdr));
  unsigned Loads = 0;
  for (unsigned I = 0; I < Header.e_phnum; ++I) {
    Elf32_Phdr Program {};
    std::memcpy(&Program, GuestVdso32Image + Header.e_phoff + I * sizeof(Program), sizeof(Program));
    if (Program.p_type != PT_LOAD) continue;
    ++Loads;
    assert(Program.p_offset == 0 && Program.p_vaddr == 0 && Program.p_flags == (PF_R | PF_X));
    assert(Program.p_filesz <= sizeof(GuestVdso32Image));
  }
  assert(Loads == 1 && GuestVdso32VvarSlot + sizeof(uint64_t) <= sizeof(GuestVdso32Image));
  const uint8_t Vsyscall[] {0xcd, 0x80, 0xc3};
  const uint8_t Sigreturn[] {0x58, 0xb8, 119, 0, 0, 0, 0xcd, 0x80};
  const uint8_t RtSigreturn[] {0xb8, 173, 0, 0, 0, 0xcd, 0x80};
  assert(std::memcmp(GuestVdso32Image + GuestVdso32Vsyscall, Vsyscall, sizeof(Vsyscall)) == 0);
  assert(std::memcmp(GuestVdso32Image + GuestVdso32Sigreturn, Sigreturn, sizeof(Sigreturn)) == 0);
  assert(std::memcmp(GuestVdso32Image + GuestVdso32RtSigreturn, RtSigreturn, sizeof(RtSigreturn)) == 0);
}

// guest-vdso-test [--child] | <ld.so> [library path]...: one run per loader (pairs of loader and library path).
int main(int Argc, char** Argv) {
  if (Argc == 2 && std::strcmp(Argv[1], "--child") == 0) return Child();
  CheckCompatImage();
  char Self[4096] {};
  assert(readlink("/proc/self/exe", Self, sizeof(Self) - 1) > 0);
  for (int Index = 1; Index + 1 < Argc; Index += 2) {
    if (access(Argv[Index], R_OK) != 0) {
      std::printf("guest vdso: %s missing, skipped\n", Argv[Index]);
      continue;
    }
    const pid_t Pid = fork();
    if (Pid == 0) StartLoader(Argv[Index], Argv[Index + 1], Self);
    int Status {};
    waitpid(Pid, &Status, 0);
    if (!WIFEXITED(Status) || WEXITSTATUS(Status) != 42) {
      std::printf("guest vdso: FAILED under %s (status %#x)\n", Argv[Index], Status);
      return 1;
    }
    std::printf("guest vdso: glibc under %s uses the vDSO\n", Argv[Index]);
  }
  std::puts("guest vdso checks passed");
}
