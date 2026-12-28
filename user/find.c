#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

// Recursive search function
//path: current directory path being searched.
//target: the filename we are looking for.
void find(char *path, char *target) {
    char buf[512], *p; //buf stores full path.. p  pointer inside buf
    int fd; //fd file descriptor for directory
    struct dirent de;//directory entry
    struct stat st; // store information about file as file and size

    // Open directory at path... If it fails, stops searching.
    if ((fd = open(path, 0)) < 0) {
        return;
    }

    // Uses fstat to check the type of the file/directory... If it fails, exit.
    if (fstat(fd, &st) < 0) {
        close(fd);
        return;
    }

    // If it's not a directory, stop recursion
    if (st.type != T_DIR) {// T_DIR Directory // if current path is NOT a directory
        close(fd);
        return;
    }

    // Prepare buffer: path + "/" + filename
    // in my notes
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)) {
        close(fd);
        return;
    }
 //buf will store path + "/" + filename for each file in the directory.
    strcpy(buf, path);
    p = buf + strlen(path);
    *p++ = '/';

    // Read directory entries
    //Loops through all files/directories inside path.
    while(read(fd, &de, sizeof(de)) == sizeof(de)) {
        if(de.inum == 0)//inum == 0 means no file here
            continue;//so skip an move to next entry

        memmove(p, de.name, DIRSIZ); // Copy the filename into buf
        p[DIRSIZ] = 0;

        // Skip . and ..
        if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            continue;

        if(stat(buf, &st) < 0) //stat tells us its file or directory
            continue;

        // If it is a matching file → print full path
        if(st.type == T_FILE && strcmp(de.name, target) == 0) {
            printf("%s\n", buf);
        }

        // If it is a directory → recurse
        if(st.type == T_DIR) {
            find(buf, target);
        }
    }

    close(fd);
}

void show_help() {
    printf("Usage: find <filename>\n");
    printf("Search for a file recursively starting from current directory.\n");
    printf("\nExamples:\n");
    printf("  find hello.txt          # Search for 'hello.txt' in current directory and subdirectories\n");
    printf("  find README             # Search for 'README' file\n");
    printf("  find ?                  # Show this help message\n");
}

int main(int argc, char *argv[])
{
    // Help feature
    if(argc == 2 && strcmp(argv[1], "?") == 0) {
        show_help();
        exit(0);
    }

    // Must have exactly one argument (the filename)
    if(argc != 2) {
        printf("Error: You must specify exactly one filename to search for\n");
        printf("Usage: find <filename>\n");
        printf("Use 'find ?' for more help\n");
        exit(1);
    }

    // Validate that filename is not empty
    if(strlen(argv[1]) == 0) {
        printf("Error: Filename cannot be empty\n");
        printf("Usage: find <filename>\n");
        exit(1);
    }

    // Start from current directory "."
    find(".", argv[1]);

    exit(0);
}
