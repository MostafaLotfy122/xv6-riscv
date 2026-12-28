#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fcntl.h"

#define MAX_LINE_LENGTH 1024

void show_help() {
    printf("Usage: diff file1.txt file2.txt\n");
    printf("Compare two files line by line and report differences.\n");
    printf("\nExamples:\n");
    printf("  diff file1.txt file2.txt    Compare two files\n");
    printf("  diff ?                      Show this help message\n");
    printf("\nOutput format:\n");
    printf("  < line    Line from first file\n");
    printf("  > line    Line from second file\n");
    printf("   Files are identical  When no differences found\n");
}
//Reads both files line-by-line. Compares each line. Prints differences.
void compareFiles(int fd1, int fd2, const char *file1_name, const char *file2_name)
{//fd1, fd2  file descriptors for the two files.

    // storage for each line from file 1 and file 2
    char line1[MAX_LINE_LENGTH];
    char line2[MAX_LINE_LENGTH];

    int line_num = 0;//counts line numbers (starting from 1)
    int differences_found = 0;//flag to check if files are identical.
    int eof1 = 0, eof2 = 0;//marks when each file reaches the end
    int n1, n2;//result of read()
    int i1, i2;//indexes in line buffers
    char c1, c2;//characters read one by one from files.

    while (1) {//Each iteration processes one line from both files.
        line_num++;

        // Read lines from both files using xv6 read()
        i1 = 0;
        i2 = 0;

        // Read line from first file
        while (i1 < MAX_LINE_LENGTH - 1) {
            n1 = read(fd1, &c1, 1);//Read one character at a time
            if (n1 <= 0) {//Stop when: newline found (\n), end of file, buffer full
                eof1 = 1;
                break;
            }
            line1[i1++] = c1;
            if (c1 == '\n') {
                break;
            }
        }
        line1[i1] = '\0';//Always terminate string with \0 for safe printing

        // Read line from second file
        while (i2 < MAX_LINE_LENGTH - 1) {
            n2 = read(fd2, &c2, 1);
            if (n2 <= 0) {
                eof2 = 1;
                break;
            }
            line2[i2++] = c2;
            if (c2 == '\n') {
                break;
            }
        }
        line2[i2] = '\0';

        //If file1 reached EOF AND file2 reached EOF,
//→ there is nothing left to compare
//→ stop the loop.
        if (eof1 && eof2) {
            break; // Both files ended
        }

        // Remove newline at the end of each line
        if (i1 > 0 && line1[i1 - 1] == '\n') {
            line1[i1 - 1] = '\0';
        }
        if (i2 > 0 && line2[i2 - 1] == '\n') {
            line2[i2 - 1] = '\0';
        }

        // Compare lines
        if (eof1 && !eof2) {
            // File1 ended but file2 has more lines
            printf("Line %d only in %s:\n", line_num, file2_name);
            printf("> %s\n", line2);
            differences_found = 1;
        } else if (!eof1 && eof2) {
            // File2 ended but file1 has more lines
            printf("Line %d only in %s:\n", line_num, file1_name);
            printf("< %s\n", line1);
            differences_found = 1;
        } else if (!eof1 && !eof2) {
            // Both files have this line - compare manually
            int same = 1;
            for (int i = 0; i < MAX_LINE_LENGTH; i++) {
                if (line1[i] != line2[i]) {//Both files still have content, so compare the lines.
                    same = 0;//If characters differ -> same = 0, break
                    break;
                }
                if (line1[i] == '\0' || line2[i] == '\0') {//If either string ends (\0), also stop comparing
                    if (line1[i] != line2[i]) {
                        same = 0;
                    }
                    break;
                }
            }
            //Print if lines are different
            if (!same) {
                printf("Line %d differs:\n", line_num);
                printf("< %s\n", line1); //< = line from file1
                printf("> %s\n", line2);//> = line from file2
                differences_found = 1;
            }
        }

        // If both files reached EOF, break
        if (eof1 && eof2) {
            break;
        }
    }
    //if no differences were found
    if (!differences_found) {
        printf("Files are identical\n");
    }
}

int main(int argc, char *argv[])
{
    // Help feature - check if user asked for help
    if (argc == 2 && (strcmp(argv[1], "?") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        show_help();
        exit(0);
    }

    // User must pass exactly 2 files
    if (argc != 3) {
        fprintf(2, "Error: You must specify exactly two files to compare\n");
        fprintf(2, "Usage: diff file1.txt file2.txt\n");
        fprintf(2, "Use 'diff ?' for help\n");
        exit(1);
    }
//Opens both files for reading only.
//If a file cannot be opened -> print error and exit.
    int fd1 = open(argv[1], O_RDONLY);
    int fd2 = open(argv[2], O_RDONLY);

    if (fd1 < 0) {
        fprintf(2, "diff: cannot open %s\n", argv[1]);
        exit(1);
    }
    if (fd2 < 0) {
        fprintf(2, "diff: cannot open %s\n", argv[2]);
        close(fd1);
        exit(1);
    }
//Compare both files
    compareFiles(fd1, fd2, argv[1], argv[2]);

    close(fd1);
    close(fd2);
    exit(0);
}
