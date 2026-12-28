#include "types.h"


//tells the compiler that kbd_intr_count is a global variable
// defined somewhere else in the kernel
extern int kbd_intr_count;//It stores the total number of keyboard interrupts.

uint64
sys_kbdint(void)//system call function executed inside the kernel
{
  return kbd_intr_count;//returns the integer count
}
