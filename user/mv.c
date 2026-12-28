//mv is used to move or rename a file.
//It takes two arguments:
/*source → the current path of the file.
destination → the new path or name.
It works by:
Using link() to create a new directory entry for the file.
Using unlink() to remove the original entry.*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    if(argc != 3) {// program requires exactly 2 arguments.
        //If the user provides fewer or more -> print usage and exit.
        printf("Usage: mv <source> <destination>\n");
        exit(1);
    }

    char *source = argv[1]; //the file you want to move/rename.
    char *dest = argv[2]; //the target location or new filename.

    // Simple approach - just try link + unlink
    if(link(source, dest) == 0) { // remove original file name and make new name

        if(unlink(source) < 0) { // unlink delete the old name
            printf("mv: cannot remove original '%s'\n", source);
            exit(1);
        }
    } else {
        printf("mv: failed to link '%s' to '%s'\n", source, dest);
        exit(1);
    }

    exit(0);
}
