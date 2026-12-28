/*cp program copies the contents of a source file to a destination file.
If the destination file does not exist, it is created.
Supports cp ? for help.*/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define BUFSIZE 512 // Buffer size for reading/writing files

int main(int argc, char *argv[])
{
    // Help feature
    if(argc == 2 && argv[1][0] == '?' && argv[1][1] == '\0') { //If the user types ? → prints usage instructions and exits.
        printf("Usage: cp <source> <destination>\n");
        printf("Copy the contents of source file to destination file.\n");
        exit(0);
    }

    // Check that exactly 2 arguments are provided: source and destination
    if(argc != 3) {
        printf("Error: Invalid number of parameters\n");
        printf("Usage: cp <source> <destination>\n");
        printf("Use 'cp ?' for help\n");
        exit(1);
    }

    char *source = argv[1];//Source filename
    char *dest = argv[2];// Destination filename
    int src_fd, dest_fd; // File descriptors for source and destination files
    char buf[BUFSIZE];//buffer to hold file data
    int n; // store num of bytes read from source file

    // Open source file for reading....If fails → print error and exit.
    if((src_fd = open(source, O_RDONLY)) < 0) {
        printf("cp: cannot open source file '%s'\n", source);
        exit(1);
    }

    // Open destination file for writing ( O_CREATE:create file if doesn't exist,O_TRUNC: truncate((delete) if exists)
    if((dest_fd = open(dest, O_CREATE | O_WRONLY | O_TRUNC)) < 0) { //O_WRONLY open file to write
        printf("cp: cannot create destination file '%s'\n", dest);
        close(src_fd);
        exit(1);
    }

    // Copy data from source to destination

//Reads up to sizeof(buf) bytes from the source file (src_fd) into the buffer (buf).
    while((n = read(src_fd, buf, sizeof(buf))) > 0) { // n= read >0 .. store num of bytes in n and loop continues while there is data to read
        if(write(dest_fd, buf, n) != n) { //Write number of bytes (n) to the destination file.
            printf("cp: write error to '%s'\n", dest);
            close(src_fd);
            close(dest_fd);
            exit(1);
        }
    }

    // Check for read error
    if(n < 0) {
        printf("cp: read error from '%s'\n", source);
        close(src_fd);
        close(dest_fd);
        exit(1);
    }

    // Close files
    close(src_fd);
    close(dest_fd);

    exit(0);
}
