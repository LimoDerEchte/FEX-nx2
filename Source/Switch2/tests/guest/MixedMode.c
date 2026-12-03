// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include <asm/ldt.h>
#include <asm/prctl.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

struct __attribute__((packed)) far_pointer {
  uint32_t offset;
  uint16_t selector;
};

static int compat_call(void *page, const void *code, size_t size, const unsigned long *restore_fs) {
  // A 32-bit far return can represent both the temporary stack and the return
  // instruction in this non-PIE binary.
  if (mprotect(page, 4096, PROT_READ | PROT_WRITE)) return -1;
  memcpy(page, code, size);
  if (mprotect(page, 4096, PROT_READ | PROT_EXEC)) return -1;
  struct far_pointer target = {(uintptr_t)page, 0x23};
  const uintptr_t stack = (uintptr_t)page + 8192;
  int result;
  asm volatile("mov %%rsp, %%r12\n\t"
               "mov %[stack], %%rsp\n\t"
               "lcall *(%[target])\n\t"
               "mov %%r12, %%rsp"
               : "=a"(result) : [stack] "r"(stack), [target] "r"(&target) : "r12", "cc", "memory");
  if (restore_fs) {
    // The compat MOV changed architectural FS. Restore glibc's base before any libc call.
    long status;
    asm volatile("syscall" : "=a"(status) : "0"((long)SYS_arch_prctl),
                 "D"((long)ARCH_SET_FS), "S"(*restore_fs) : "rcx", "r11", "cc", "memory");
    if (status) _exit(1);
  }
  return result;
}

int main(void) {
  setvbuf(stdout, NULL, _IOLBF, 0);
  const int pid = getpid();
  puts("TAP version 13");
  void *page = mmap(NULL, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
  const unsigned char getpid_code[] = {0xb8, 20, 0, 0, 0, 0xcd, 0x80, 0xcb};
  unsigned long fs = 0, after = 0;
  const int set_fs = syscall(SYS_arch_prctl, ARCH_GET_FS, &fs) == 0 &&
                     syscall(SYS_arch_prctl, ARCH_SET_FS, fs) == 0;
  static unsigned value = 0x4d39;
  struct user_desc desc = {.entry_number = 1, .base_addr = (uintptr_t)&value,
                           .limit = 0xfffff, .seg_32bit = 1, .limit_in_pages = 1, .useable = 1};
  const unsigned char ldt_code[] = {
    0x66, 0xb8, 0x0f, 0,         // mov $0xf, %ax (LDT entry 1, RPL 3)
    0x8e, 0xe0,                  // mov %ax, %fs
    0x64, 0xa1, 0, 0, 0, 0,      // mov %fs:0, %eax
    0xcb,                        // lret
  };
  const int ldt_ok = set_fs && page != MAP_FAILED && syscall(SYS_modify_ldt, 0x11, &desc, sizeof(desc)) == 0 &&
                     compat_call(page, ldt_code, sizeof(ldt_code), &fs) == (int)value &&
                     syscall(SYS_arch_prctl, ARCH_GET_FS, &after) == 0 && after == fs;
  printf("%s 1 - 64-bit LDT write, i386 FS read, and 64-bit FS restore\n", ldt_ok ? "ok" : "not ok");
  if (!ldt_ok) puts("# failed: 64-bit LDT write, i386 FS read, and 64-bit FS restore");
  const int far_ok = page != MAP_FAILED && compat_call(page, getpid_code, sizeof(getpid_code), NULL) == pid;
  printf("%s 2 - far call to i386 getpid\n", far_ok ? "ok" : "not ok");
  if (!far_ok) puts("# failed: far call to i386 getpid");
  long result;
  asm volatile("int $0x80" : "=a"(result) : "0"(20L) : "cc", "memory");
  const int int_ok = result == pid;
  printf("%s 3 - int 0x80 from 64-bit code\n", int_ok ? "ok" : "not ok");
  if (!int_ok) puts("# failed: int 0x80 from 64-bit code");
  const int fs_ok = set_fs && syscall(SYS_arch_prctl, ARCH_GET_FS, &after) == 0 && after == fs;
  printf("%s 4 - arch_prctl FS base survives a far call without a segment load\n", fs_ok ? "ok" : "not ok");
  if (!fs_ok) puts("# failed: arch_prctl FS base survives a far call without a segment load");

  // An i386 mmap2 from a 64-bit process gets an address below 4 GiB (Linux picks the compat mmap base with
  // in_32bit_syscall()), so the 32-bit result in eax is the whole address.
  long mapped;
  asm volatile("push %%rbp\n\t"
               "xor %%ebp, %%ebp\n\t"
               "int $0x80\n\t"
               "pop %%rbp"
               : "=a"(mapped) : "0"(192L), "b"(0L), "c"(4096L), "d"((long)(PROT_READ | PROT_WRITE)),
                 "S"((long)(MAP_PRIVATE | MAP_ANONYMOUS)), "D"(-1L) : "cc", "memory");
  int mmap_ok = mapped > 0 && (unsigned long)mapped < 0xfffff000ul;
  if (mmap_ok) {
    *(volatile unsigned *)(uintptr_t)mapped = 0x1234;
    mmap_ok = *(volatile unsigned *)(uintptr_t)mapped == 0x1234 && munmap((void *)(uintptr_t)mapped, 4096) == 0;
  }
  printf("%s 5 - i386 mmap2 from 64-bit code maps below 4 GiB\n", mmap_ok ? "ok" : "not ok");
  if (!mmap_ok) puts("# failed: i386 mmap2 from 64-bit code maps below 4 GiB");

  if (page != MAP_FAILED) munmap(page, 8192);
  const unsigned passed = far_ok + int_ok + fs_ok + ldt_ok + mmap_ok, failed = 5 - passed;
  printf("1..5\n# mixed-mode summary: %u/%u/0 (passed/failed/skipped)\n", passed, failed);
  const char *path = getenv("FEX_SUITE_RESULTS");
  if (path) {
    const int fd = open(path, O_WRONLY | O_APPEND | O_CLOEXEC);
    if (fd >= 0) {
      dprintf(fd, "mixed-mode %u %u 0\n", passed, failed);
      close(fd);
    }
  }
  return failed ? 1 : 42;
}
