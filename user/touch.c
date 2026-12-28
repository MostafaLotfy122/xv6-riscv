//If the file does not exist, it creates an empty file.
//If the file already exists, it prints an error.
//Supports touch ? for help.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(int argc, char *argv[])
{
    // Check for help - compare characters directly
    if(argc == 2) {//touch ?
        if(argv[1][0] == '?' && argv[1][1] == '\0') { // if usewr write ? print and end
            printf("Usage: touch <filename>\n");
            printf("Create empty file if it doesn't exist\n");
            printf("Error if file already exists\n");
            exit(0);
        }
    }

    // Check number of parameters
    if(argc != 2) { // program only accepts exactly one filename
        printf("Usage: touch <filename>\n");
        printf("Use 'touch ?' for help\n");
        exit(1);
    }

    char *filename = argv[1];//filename stores the name to create
    struct stat st;//st used for checking file

    // Check if file exists
    //Uses stat() to check if the file exists. If it exists -> print error and exit.
    if(stat(filename, &st) >= 0) {
        printf("Error: File exists: %s\n", filename);
        exit(1);
    }

    // Create file
    int fd = open(filename, O_CREATE | O_WRONLY);
//O_CREATE → create file if it doesn’t exist.
//O_WRONLY → open for writing.
    if(fd >= 0) {
        close(fd); //Close the file descriptor after creating the file
        printf("Created: %s\n", filename); //Print success message.
    }

    exit(0);
}
