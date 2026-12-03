// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <unistd.h>

int main(void) {
  execl("/bin/bash", "bash", "--noprofile", "--norc", "./compat32-acceptance.sh", (char *)NULL);
  perror("exec /bin/bash");
  return 127;
}
