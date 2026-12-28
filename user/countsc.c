#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    int start = countsyscall(); //read current syscall count
    printf("Start: %d\n", start);

    // systems call that increases counters
    getpid();
    sleep(0);

    int end = countsyscall(); //Reads updated counter.
    printf("End: %d\n", end);
    //Shows how many system calls happened between the two readings
    printf("Difference: %d\n", end - start);


    exit(0);
}
