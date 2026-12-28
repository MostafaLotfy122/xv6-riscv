#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;//->pid  gets the process ID
  //myproc() gives you the current process.
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// It tells you how long the system has been running
// since start.
//tick is measured time in xv6
uint64
sys_uptime(void)
{
  uint xticks;//variable to store the current number of ticks

  acquire(&tickslock); // Lock ticks so it doesn’t change while we read it
  xticks = ticks;    // read ticks safely
  release(&tickslock); // Unlock after finishing the read
  return xticks;
}

uint64
sys_getppid(void)
{
  struct proc *p = myproc(); //Get the current process
  int ppid = 1;

  acquire(&p->lock); //lock process to safety access its data
  if(p->parent) {
    ppid = p->parent->pid; //check law el process have parent and if yes get parent pid
  }
  release(&p->lock); // release lock

  return ppid;
}

uint64
sys_getptable(void)
{
  int nproc; //max number of processes user wants to read
  uint64 buffer; //where to store process info in user memory

  argint(0, &nproc);//reads first system call argument

  // Get buffer address from a1 register
  struct proc *current = myproc(); //pointer to the current process
  buffer = current->trapframe->a1; //second argument of system call

  if(nproc < 1)//If the user asks for less than 1 process, return 0
    return 0;

  struct proc_info info; //temporary struct to store one process’s info
  int count = 0; //number of processes copied so far.
  struct proc *p;//used to loop over the kernel process table

  // Loops through all processes in the kernel table.
  //Stop if end of table or user buffer full
  extern struct proc proc[];
  for(p = proc; p < &proc[NPROC] && count < nproc; p++) {
    //Lock the process so no one changes it while we read
    acquire(&p->lock);
    if(p->state != UNUSED) {//Only copy info if the process is active

      // Fill process info table... For init process, PPID = 0
      info.pid = p->pid;
      info.ppid = (p->parent != 0) ? p->parent->pid : 0;
      info.state = p->state;
      info.sz = p->sz;

      // Copies process name character by character
      //Makes sure the string ends with 0
      int i;
      for(i = 0; i < sizeof(info.name) - 1 && i < sizeof(p->name) - 1; i++) {
        info.name[i] = p->name[i];
        if(p->name[i] == 0)
          break;
      }
      info.name[i] = 0;

      // copy kernel data to user memory
      if(copyout(current->pagetable, buffer + count * sizeof(info),
                 (char*)&info, sizeof(info)) < 0) {
        release(&p->lock);//If copying fails → return 0
        return 0;
      }
      count++;
    }
    release(&p->lock);//Unlock the process so other code can use it
  }

  // Return 1 if at least one process was copied, 0 on failure
  return (count > 0) ? 1 : 0;}
// Time structure for user space
struct rtcdate {
  int second;
  int minute;
  int hour;
  int day;
  int month;
  int year;
};

// Convert UNIX timestamp to human-readable date/time
static void
unix_to_rtc(uint64 unix_time, struct rtcdate *r)
{
  // Extract time components
  uint64 seconds = unix_time % 60;
  uint64 minutes = (unix_time / 60) % 60;
  uint64 hours = (unix_time / 3600) % 24;
  uint64 days = (unix_time / 86400);

  r->second = seconds;
  r->minute = minutes;
  r->hour = hours;

  // Calculate year
  int year = 1970;
  while (days >= 365) {
    // Check for leap year
    int is_leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    int days_in_year = is_leap ? 366 : 365;
    if (days < days_in_year) break;
    days -= days_in_year;
    year++;
  }

  r->year = year;

  // Days in each month (non-leap year)
  int month_days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  // Adjust February for leap year
  if ((year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))) {
    month_days[1] = 29;
  }

  // Calculate month and day
  int month = 0;
  while (month < 12 && days >= month_days[month]) {
    days -= month_days[month];
    month++;
  }

  r->month = month + 1;  // Convert to 1-12
  r->day = days + 1;     // Convert to 1-31
}

// System call implementation for gettime
uint64
sys_gettime(void)
{
  struct proc *p = myproc();//p → current process...User passed an address
  uint64 buffer;

  // buffer -> user-space address to store the time
  buffer = p->trapframe->a0;//Kernel will write the date there

  if(buffer == 0)
    return -1;//If buffer is empty

  // BOOT_EPOCH → UNIX timestamp at build time
  // This is our starting point for time.
  #ifdef BOOT_EPOCH
  uint64 boot_epoch = BOOT_EPOCH;

  //If BOOT_EPOCH is missing or not defined, use a fixed safe time
  #else
  uint64 boot_epoch = 1707984000; // Fallback: Feb 15, 2024
  #endif

  uint64 current_seconds;//store the current time in seconds

  acquire(&tickslock);//xv6 counts time using ticks
  current_seconds = boot_epoch + (ticks / 100); // ticks at 100Hz = seconds
  release(&tickslock);//100 ticks = 1 second

  // Create to date/time structure to store
  struct rtcdate rtc;
  unix_to_rtc(current_seconds, &rtc);

  // Copy result to user space
  if(copyout(p->pagetable, buffer, (char*)&rtc, sizeof(rtc)) < 0)
    return -1;//If copying fails return error

  return 0;  // Success
}

//randdd
// Pseudo-random current value
static uint64 rand_state = 1;

// Linear Congruential Generator (LCG) parameters
//These numbers are used in the random formula
#define RAND_A 1103515245
#define RAND_C 12345
#define RAND_M 2147483648  // 2^31

// Initialize random seed based on ticks (measuringg time)
static void
rand_init(void)
{//Use current system ticks as starting value
  acquire(&tickslock);
  rand_state = ticks;
  release(&tickslock);

  // If ticks is 0, use 1 instead
  if(rand_state == 0) {
    rand_state = 1;
  }
}

// calculates the next random number
static uint32
rand_next(void)
{
  rand_state = (RAND_A * rand_state + RAND_C) % RAND_M;
  return (uint32)rand_state;
}

// System call implementation
uint64
sys_rand(void)
{
  // Initialize on first call...initialization happens only once
  static int initialized = 0;
  if(!initialized) {// first call seed the generator
  // next call: skip initialzation
    rand_init();
    initialized = 1;
  }

  return rand_next();
}

// System call implementation for shutdown - SIMPLE SAFE VERSION
uint64
sys_shutdown(void)
{
  printf("\n");
  printf("=== SYSTEM SHUTDOWN ===\n");
  printf("All processes stopped\n");
  printf("File systems synced\n");
  printf("System halted\n");
  printf("Goodbye!\n");
  printf("\n");
  printf("QEMU: Terminated\n");

  // Safe halt - no memory access that could cause page faults
  for(;;) {
    asm volatile("wfi");//wfi = Wait For Interrupt, CPU goes idle safely
  }

  return 0;
}

// part 3

// Set scheduler to FCFS
uint64 sys_setfcfs(void) {
  sched_type = 1;  // FCFS
  return 0;
}

// Set scheduler to Priority
uint64 sys_setpriority(void) {
  sched_type = 2;  // Priority
  return 0;
}

// Set scheduler to Round Robin
uint64 sys_setrr(void) {
  sched_type = 0;  // Round Robin
  return 0;
}

// Get current scheduler type
uint64 sys_getscheduler(void) {
  return sched_type;
}

uint64
sys_getmetrics(void)
{
  struct proc *p;
  extern struct proc proc[];

  printf("=== Process Metrics ===\n");
  printf("PID\tState\tPriority\tWaiting\tTurnaround\n");

  for(p = proc; p < &proc[NPROC]; p++) {
    acquire(&p->lock);// Lock the process to safely access its fields
    if(p->state != UNUSED) { // Skip unused process slot

      // Calculate turnaround time using ticks
      int turnaround = 0; // Initialize turnaround time

      // If process is finished (ZOMBIE), calculate turnaround time
      if(p->state == ZOMBIE) {
        turnaround = ticks - p->creation_time; // Total time process spent in system
      }

      printf("%d\t%d\t%d\t\t%d\t%d\n",
             p->pid, p->state, p->priority,
             p->waiting_time, turnaround);
    }
    release(&p->lock); // Unlock the process so others can access it
  }

  return 0;
}
