#include "types.h"
#include "syscall.h"

extern int syscall_count; //imports the global counter from elsewhere in the kernel

uint64//means it will return a 64-bit integer
sys_countsyscall(void)//defines a system call function in the kernel named sys_countsyscall.
{//(void) means the function does not take any arguments.
  return syscall_count;//returns the total number of system calls seen so far
}
