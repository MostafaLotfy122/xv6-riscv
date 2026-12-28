#include "kernel/types.h"
#include "user/user.h"

int main() {
  int count = kbdint();//Calls the system call
  printf("Keyboard interrupts since boot: %d\n", count);
//returns how many keystrokes occurred
  exit(0);
}
