#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_PROCS 64//max number of processes to read

int main() {
    struct pstat procs[MAX_PROCS];//array to store process info
    int result;

    result = getptable(MAX_PROCS, procs); //Calls getptable , Copies process table into procs
    if(result == 0) {
        printf("Failed to get process table\n");
        exit(1);//Checks if the system call failed
    }

    printf("PID\tPPID\tSTATE\tNAME\t\tSIZE\n");
    printf("---\t----\t-----\t----\t\t----\n");

    int count = 0;
    for(int i = 0; i < MAX_PROCS; i++) {//Loops array of processes
        if(procs[i].pid == 0 && i > 0)//Stops when an unused slot is found (pid == 0), except the first entry
            break;

            //Converts the numeric state to a readable string
        char *state;
        switch(procs[i].state) {
            case 0: state = "UNUSED"; break;
            case 1: state = "USED"; break;
            case 2: state = "SLEEP"; break;
            case 3: state = "RUNBL"; break;
            case 4: state = "RUN"; break;
            case 5: state = "ZOMBIE"; break;
            default: state = "???"; break;
        }
        printf("%d\t%d\t%s\t%s\t\t%p\n",
               procs[i].pid, procs[i].ppid, state, procs[i].name, (void*)procs[i].sz);
        count++;
    }

    printf("Total processes: %d\n", count);
    printf("System call returned: %d (1 = success)\n", result);
    exit(0);
}
