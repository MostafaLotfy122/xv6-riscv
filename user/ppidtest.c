| 6363
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int pid, ppid;
    // get current process and parent id145263
    |
    pid = getpid();
    ppid = getppid();

    printf("Process ID: %d\n", pid);
    printf("Parent Process ID: %d\n", ppid);

    // Test with fork to see different parent
    //Return value:
    //0 -> child process
    //> 0 -> parent process
    //-1 -> fork failed
    int ret = fork();
    if(ret == 0) {
        // Child process
        printf("Child - PID: %d, Parent PID: %d\n", getpid(), getppid());
    } else if(ret > 0) {
        // Parent process
        wait(0);  // Wait for child to finish
        printf("Parent - PID: %d, Parent PID: %d\n", getpid(), getppid());
    } else {
        printf("fork failed\n");
    }

    exit(0);
}
