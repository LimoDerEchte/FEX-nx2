// SPDX-License-Identifier: MIT
// The smallest i386 program: M9 Task 1 acceptance for 32-bit process start. Built twice (make hello32): static
// (hello32-static.elf, which needs only the kernel interface) and dynamic (hello32.elf, which also needs ld-linux.so.2
// and the i386 libc). Each prints a line and exits 42.
#include <string.h>
#include <unistd.h>

int main(void) {
  static const char Line[] = "hello32: i386 program running\n";
  if (write(1, Line, strlen(Line)) != (ssize_t)strlen(Line)) return 1;
  return 42;
}
