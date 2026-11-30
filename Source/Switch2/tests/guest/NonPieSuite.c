// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <linux/futex.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/auxv.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static unsigned Passed, Failed;
static char Buffer[32];
static volatile unsigned ForkPrivate;
static const char Message[] = "non-PIE data\n";
static const char *volatile Absolute = Message;
static volatile char *FaultPage;

static void OnSegv(int Signal, siginfo_t *Info, void *Context) {
  (void)Context;
  _exit(Signal == SIGSEGV && Info->si_code == SEGV_ACCERR && Info->si_addr == FaultPage ? 42 : 1);
}

static void Check(const char *Name, int Good) {
  if (Good) {
    ++Passed;
    printf("ok %u %s\n", Passed + Failed, Name);
  } else {
    ++Failed;
    printf("not ok %u %s\n", Passed + Failed, Name);
    printf("# failed: %s\n", Name);
  }
}

static int WaitFor(pid_t Child, int Code) {
  int Status = 0;
  return Child > 0 && waitpid(Child, &Status, 0) == Child && WIFEXITED(Status) && WEXITSTATUS(Status) == Code;
}

static int CheckSplitStackAccess(size_t Page) {
  char *Stack = mmap(NULL, 4 * Page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Stack == MAP_FAILED) return 0;
  // The temporary stack pointer puts the return address across a page boundary.
  unsigned long Result;
  asm volatile("mov %%rsp, %%r11\n\t"
               "mov %[stack], %%rsp\n\t"
               "call 1f\n\t"
               "jmp 2f\n"
               "1: mov $42, %%eax\n\t"
               "ret\n"
               "2: mov %%r11, %%rsp"
               : "=a"(Result) : [stack] "r"(Stack + 2 * Page + 4) : "r11", "memory");
  const int Unmapped = munmap(Stack, 4 * Page);
  return Result == 42 && Unmapped == 0;
}

static int CheckRewrittenCode(size_t Page) {
  unsigned char *Code = mmap(NULL, Page, PROT_READ | PROT_WRITE | PROT_EXEC,
                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Code == MAP_FAILED) return 0;
  static const unsigned char Return42[] = {0xb8, 42, 0, 0, 0, 0xc3};
  memcpy(Code, Return42, sizeof(Return42));
  int (*Run)(void) = (int (*)(void))Code;
  const int First = Run();
  ((volatile unsigned char *)Code)[1] = 43;
  const int Second = Run();
  if (mprotect(Code, Page, PROT_READ | PROT_EXEC)) return 0;
  const int ReadOnly = Run();
  if (mprotect(Code, Page, PROT_READ | PROT_WRITE)) return 0;
  ((volatile unsigned char *)Code)[1] = 44;
  if (mprotect(Code, Page, PROT_READ | PROT_EXEC)) return 0;
  const int Reprotected = Run();
  const int Unmapped = munmap(Code, Page);
  return First == 42 && Second == 43 && ReadOnly == 43 && Reprotected == 44 && Unmapped == 0;
}

struct SharedFork {
  unsigned Ready;
  unsigned Count;
};

static int RunForkWorker(struct SharedFork *State) {
  __atomic_add_fetch(&State->Ready, 1, __ATOMIC_SEQ_CST);
  struct timespec Start, Now;
  if (clock_gettime(CLOCK_MONOTONIC, &Start)) return 0;
  while (__atomic_load_n(&State->Ready, __ATOMIC_ACQUIRE) != 2) {
    if (clock_gettime(CLOCK_MONOTONIC, &Now) || Now.tv_sec - Start.tv_sec >= 3) return 0;
  }
  for (unsigned Index = 0; Index < 20000; ++Index) {
    __atomic_add_fetch(&State->Count, 1, __ATOMIC_SEQ_CST);
  }
  return 1;
}

static void CheckSharedAlias(size_t Page) {
  const int Fd = memfd_create("non-pie-alias", MFD_CLOEXEC);
  if (Fd < 0 || ftruncate(Fd, (off_t)Page)) {
    Check("shared_alias", 0);
    if (Fd >= 0) close(Fd);
    return;
  }
  uint32_t *First = mmap(NULL, Page, PROT_READ | PROT_WRITE, MAP_SHARED, Fd, 0);
  uint32_t *Second = mmap(NULL, Page, PROT_READ | PROT_WRITE, MAP_SHARED, Fd, 0);
  close(Fd);
  Check("shared_alias", First != MAP_FAILED && Second != MAP_FAILED && First != Second);
  if (First != MAP_FAILED && Second != MAP_FAILED && First != Second) {
    __atomic_store_n(First + 1, 11, __ATOMIC_RELEASE);
    const pid_t Child = fork();
    if (Child == 0) {
      const struct timespec Timeout = {3, 0};
      if (munmap(First, Page) || __atomic_load_n(Second + 1, __ATOMIC_ACQUIRE) != 11) _exit(1);
      _exit(syscall(SYS_futex, Second, FUTEX_WAIT, 0, &Timeout, NULL, 0) == 0 ? 42 : 1);
    }
    int Woke = 0;
    const struct timespec Delay = {0, 1000000};
    for (unsigned Attempt = 0; Child > 0 && Attempt < 1500 && !Woke; ++Attempt) {
      Woke = syscall(SYS_futex, First, FUTEX_WAKE, 1, NULL, NULL, 0) == 1;
      if (!Woke) nanosleep(&Delay, NULL);
    }
    const int Reaped = WaitFor(Child, 42);
    Check("shared_alias_futex", Woke && Reaped);
  }
  if (First != MAP_FAILED) munmap(First, Page);
  if (Second != MAP_FAILED && Second != First) munmap(Second, Page);
}

int main(int Argc, char **Argv) {
  if (Argc == 2 && !strcmp(Argv[1], "--exec-child")) {
    return Absolute == Message && Buffer[0] == 0 ? 42 : 1;
  }
  setvbuf(stdout, NULL, _IOLBF, 0);
  puts("TAP version 13");
  Check("fixed_data", (uintptr_t)Absolute < 0x8000000 && Absolute == Message);
  Check("auxv", getauxval(AT_ENTRY) >= 0x10000 && getauxval(AT_ENTRY) < 0x8000000 &&
                getauxval(AT_PHDR) != 0 && getauxval(AT_PHNUM) != 0);
  Check("bss", Buffer[0] == 0 && Buffer[sizeof(Buffer) - 1] == 0);
  Check("write_rodata", write(STDOUT_FILENO, Message, sizeof(Message) - 1) == sizeof(Message) - 1);
  int Zero = open("/dev/zero", O_RDONLY | O_CLOEXEC);
  memset(Buffer, 1, sizeof(Buffer));
  Check("read_bss", Zero >= 0 && read(Zero, Buffer, sizeof(Buffer)) == sizeof(Buffer) &&
                    Buffer[0] == 0 && Buffer[sizeof(Buffer) - 1] == 0);
  if (Zero >= 0) close(Zero);

  const size_t Page = (size_t)sysconf(_SC_PAGESIZE);
  char *Low = mmap(NULL, Page, PROT_READ | PROT_WRITE, MAP_32BIT | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  Check("map32", Low != MAP_FAILED && (uintptr_t)Low < 0x80000000);
  if (Low != MAP_FAILED) {
    Low[0] = 72;
    Check("protect", mprotect(Low, Page, PROT_READ) == 0 && Low[0] == 72);
    errno = 0;
    void *Collision = mmap(Low, Page, PROT_READ, MAP_FIXED_NOREPLACE | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    Check("fixed_collision", Collision == MAP_FAILED && errno == EEXIST);
    Check("unmap", munmap(Low, Page) == 0);
    void *Fixed = mmap(Low, Page, PROT_READ | PROT_WRITE, MAP_FIXED_NOREPLACE | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    Check("fixed_remap", Fixed == Low && Low[0] == 0);
    if (Fixed != MAP_FAILED) munmap(Fixed, Page);
  }

  const uintptr_t Break = (uintptr_t)syscall(SYS_brk, 0);
  const int Grew = Break && (uintptr_t)syscall(SYS_brk, Break + Page) == Break + Page;
  Check("brk_grow", Grew);
  if (Grew) {
    *(volatile char *)Break = 19;
    Check("brk_store_shrink", *(volatile char *)Break == 19 &&
                              (uintptr_t)syscall(SYS_brk, Break) == Break);
  }
  struct SharedFork *Shared = mmap(NULL, Page, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  Check("shared_map", Shared != MAP_FAILED);
  if (Shared != MAP_FAILED) {
    ForkPrivate = 12;
    pid_t Child = fork();
    if (Child == 0) {
      if (ForkPrivate != 12) _exit(1);
      ForkPrivate = 31;
      _exit(RunForkWorker(Shared) ? 42 : 1);
    }
    const int Ran = Child > 0 && RunForkWorker(Shared);
    const int Reaped = WaitFor(Child, 42);
    Check("fork_private_shared", Ran && Reaped && ForkPrivate == 12 && Shared->Count == 40000);
    munmap(Shared, Page);
  }
  char Path[4096];
  const ssize_t Length = readlink("/proc/self/exe", Path, sizeof(Path) - 1);
  Check("self_exe", Length > 0);
  if (Length > 0) {
    Path[Length] = 0;
    pid_t Child = fork();
    if (Child == 0) {
      execl(Path, Path, "--exec-child", (char *)NULL);
      _exit(127);
    }
    Check("fork_exec_fixed", WaitFor(Child, 42));
    Child = fork();
    if (Child == 0) {
      execl("/bin/sh", "sh", "-c", "exec \"$1\" --exec-child", "sh", Path, (char *)NULL);
      _exit(127);
    }
    Check("exec_pie_then_fixed", WaitFor(Child, 42));
  }
  errno = 0;
  execl("/dev/null", "null", (char *)NULL);
  Check("failed_exec_preserves_image", errno != 0 && Absolute == Message);
  int Protected = 1;
  for (int Write = 0; Write < 2; ++Write) {
    const pid_t FaultChild = fork();
    if (FaultChild == 0) {
      struct sigaction Action = {.sa_sigaction = OnSegv, .sa_flags = SA_SIGINFO};
      sigemptyset(&Action.sa_mask);
      FaultPage = mmap(NULL, Page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
      if (FaultPage == MAP_FAILED || sigaction(SIGSEGV, &Action, NULL)) _exit(1);
      *FaultPage = 42;
      if (*FaultPage != 42 || mprotect((void *)FaultPage, Page, Write ? PROT_READ : PROT_NONE)) _exit(1);
      if (Write) {
        if (*FaultPage != 42) _exit(1);
        *FaultPage = 1;
      } else {
        (void)*FaultPage;
      }
      _exit(1);
    }
    Protected &= WaitFor(FaultChild, 42);
  }
  Check("protected_page_signal", Protected);
  const pid_t RewriteChild = fork();
  if (RewriteChild == 0) {
    alarm(5);
    _exit(CheckRewrittenCode(Page) ? 42 : 1);
  }
  Check("rewritten_code", WaitFor(RewriteChild, 42));
  Check("split_stack_call", CheckSplitStackAccess(Page));
  CheckSharedAlias(Page);
  if (Argc == 2 && !strcmp(Argv[1], "--python")) {
    const pid_t Child = fork();
    if (Child == 0) {
      execl("/usr/bin/python3.12", "python3.12", "-c",
            "import sys, pathlib, tempfile, compileall; "
            "d = tempfile.TemporaryDirectory(); "
            "(pathlib.Path(d.name) / 'fixture.py').write_text('answer = 42\\n'); "
            "sys.exit(42 if compileall.compile_dir(d.name, quiet=1) else 1)", (char *)NULL);
      _exit(127);
    }
    Check("ubuntu_python_compileall", WaitFor(Child, 42));
  }
  printf("1..%u\n", Passed + Failed);
  printf("# non-pie-suite summary: %u/%u/0 (passed/failed/skipped)\n", Passed, Failed);
  const char *Results = getenv("FEX_SUITE_RESULTS");
  if (Results) {
    int Fd = open(Results, O_WRONLY | O_APPEND | O_CLOEXEC);
    if (Fd >= 0) {
      dprintf(Fd, "non-pie-suite %u %u 0\n", Passed, Failed);
      close(Fd);
    }
  }
  return Failed ? 1 : 42;
}
