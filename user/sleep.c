#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
//argc -> number of arguments    sleep 5 -> argc = 2
//argv[] -> actual arguments, e.g. sleep 5 -> argv[1] = "5"
{

  if(argc == 2 && strcmp(argv[1], "?") == 0) { //strcmp compare strings
     //law el user write kalmaten wa el kelma el tanya ? yeb2a el user 3ayez help
    //law el kalam dah 7asal yarou7 ya5roug men el code
     printf("Usage: sleep number\n");
    exit(0);
  }

  if (strcmp(argv[1], "?") == 0){
    printf ("Usage: sleep number1");
  }

  //law el user makatabsh kalmaten yeb2a 8alat fa yaro7 yetba3 dah
  if(argc != 2) {
    printf("Invalid command, you can only use a single number\n");
    exit(0);
  }

  int sleeptime = atoi(argv[1]); // haykoun feha rakam ell sleep wa el atoi bay7awel el string le int

  if(sleeptime < 0) {
    //sleep  only positive
    printf("Invalid number! sleep time must be non-negative.\n");
    exit(0);
  }

  printf("Starting sleep for %d\n", sleeptime); //bayebda2 ya sleep
  sleep(sleeptime); // bayefdal saket tol fatret el sleep
  printf("Finished sleeping...\n"); // 5alas sleep

  exit(0); // yetla3 men el code
}
