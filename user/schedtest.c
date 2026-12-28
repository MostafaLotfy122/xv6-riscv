
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Simulate CPU work for a process
void do_work(int pid, char* name, int iterations) {
  for(int i = 0; i < iterations; i++);//loop to simulate
  printf("%s (PID: %d) finished\n", name, pid);
}

int main() {
  //Prints a header and the current scheduler type
  printf("=== CPU Scheduler Test ===\n");
  printf("Initial scheduler: %d (0=RR, 1=FCFS, 2=PRIORITY)\n\n", getscheduler());
//getscheduler() is a system call that returns the active scheduler.

  // TEST 1: FCFS CLEAR DEMONSTRATION
  printf("1. FCFS TEST - Should run in creation order:\n");
  printf("   Process A (created first) -> Process B (created second)\n");
  setfcfs();// Switch scheduler to FCFS

  // Process A - created first
  // prints its PID, does some simulated work, then exits
  if(fork() == 0) {
    int mypid = getpid();
    printf("   [FCFS-A] PID %d started (created first)\n", mypid);
    do_work(mypid, "[FCFS-A]", 2000000);
    exit(0);
  }

  sleep(3); // Clear delay for FCFS

  // Process B - created later
  //Creates Process B after a delay so FCFS will run A first.
  if(fork() == 0) {
    int mypid = getpid();
    printf("   [FCFS-B] PID %d started (created second)\n", mypid);
    do_work(mypid, "[FCFS-B]", 1000000);
    exit(0);
  }

  wait(0);
  wait(0);// Wait for both children to finish
  printf("   ✓ FCFS test completed\n\n");


  // TEST 2: PRIORITY CLEAR DEMONSTRATION

  printf("2. PRIORITY TEST - Should run by priority:\n");
  printf("   (All have same priority=0 by default)\n");
  setpriority();// Switch to Priority scheduler

  // Process 1
  if(fork() == 0) {
    int mypid = getpid();
    printf("   [PRIO-1] PID %d started\n", mypid);
    do_work(mypid, "[PRIO-1]", 1500000);
    exit(0);
  }

  sleep(1);// Small delay

  // Process 2
  if(fork() == 0) {
    int mypid = getpid();
    printf("   [PRIO-2] PID %d started\n", mypid);
    do_work(mypid, "[PRIO-2]", 1200000);
    exit(0);
  }

  wait(0);
  wait(0);//Wait for both processes and print completion.
  printf("   ✓ Priority test completed\n\n");


  // TEST 3: DYNAMIC SWITCHING

  printf("3. DYNAMIC SWITCHING TEST:\n");
  printf("   Start in FCFS -> Switch to Priority\n");

  setfcfs();
  printf("   Current: FCFS\n");

  if(fork() == 0) {// Child process under FCFS
    int mypid = getpid();
    printf("   [DYN-1] PID %d started under FCFS\n", mypid);
    do_work(mypid, "[DYN-1]", 1800000);
    exit(0);
  }

  // Switch scheduler while process is running
  sleep(1);
  setpriority();
  printf("   Switched to: Priority\n");

  wait(0);
  printf("   ✓ Dynamic switching test completed\n\n");


  // FINAL METRICS
  printf("4. PERFORMANCE METRICS:\n");
  getmetrics();

  // Restore default
  setrr();


  return 0;
}
