//tail prints the last lines of a files
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define DEFAULT_LINES 10
#define MAX_LINES 20
#define LINE_SIZE 64

void print_help() { // tail ? // Shows examples of default behavior and using -n.
    printf("Usage: tail [OPTION]... [FILE]...\n");
    printf("Display the last N lines of a file.\n\n");
    printf("Options:\n");
    printf("  -n NUM    output the last NUM lines (default: 10)\n");
    printf("  ?         show this help message\n\n");
    printf("Examples:\n");
    printf("  tail file.txt           # S`6how last 10 lines of file.txt\n");
    printf("  tail -n 5 file.txt      # Show last 5 lines of file.txt\n");
}

int main(int argc, char *argv[]) {
    int num_lines = DEFAULT_LINES;//Initialize number of lines to show to default (10)
    char *filename = 0; //stores file name

    // Help feature
    //If user types tail ? -> call help function and exit
    if (argc == 2 && argv[1][0] == '?' && argv[1][1] == '\0') {
        print_help();
        exit(0);
    }

    // Parse -n flag
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {//Compare the current argument to "-n".
        // If it matches, the user wants to specify the number of lines.
            if (i + 1 >= argc) {//Check if next argument exists

//If not → user did not provide a number → print error and exit.
                printf("tail: option requires an argument -- 'n'\n");
                printf("Usage: tail -n NUM [FILE]\n");
                exit(1);
            }
            num_lines = atoi(argv[++i]);//Move to the next argument (++i) and convert it to an integer using atoi.
            // Store result in num_lines
            if (num_lines <= 0) {//If user entered 0 or negative //only positive
               printf("tail: invalid number of lines: '%s'\n", argv[i]);// error message
                exit(1);// exit
            }
            if (num_lines > MAX_LINES) {
                //Prevent requesting more lines than buffer can handle (MAX_LINES = 20).Avoids stack overflow or memory issues.
                printf("tail: too many lines (max: %d)\n", MAX_LINES);
                exit(1);
            }
        }
        else if (argv[i][0] != '-') {//If argument does not start with -, it is considered a filename.
            if (filename != 0) {//Only one filename is allowed
                printf("tail: too many files specified\n");//if filename is already set
                exit(1);//exit with error.
            }
            filename = argv[i];
        }
        else {
            printf("tail: invalid option -- '%s'\n", argv[i]);
            printf("Use 'tail ?' for help\n");
            exit(1);
        }
    }

    if (filename == 0) {//Check if a filename was provided.
        printf("tail: please specify a filename\n");
        exit(1);
    }

    int fd = open(filename, 0);//Open file in read-only mode.
    if (fd < 0) {
        printf("tail: cannot open '%s'\n", filename);
        exit(1);
    }

    // Use individual line buffers to avoid large stack allocation
    char line0[LINE_SIZE], line1[LINE_SIZE], line2[LINE_SIZE], line3[LINE_SIZE];
    char line4[LINE_SIZE], line5[LINE_SIZE], line6[LINE_SIZE], line7[LINE_SIZE];
    char line8[LINE_SIZE], line9[LINE_SIZE], line10[LINE_SIZE], line11[LINE_SIZE];
    char line12[LINE_SIZE], line13[LINE_SIZE], line14[LINE_SIZE], line15[LINE_SIZE];
    char line16[LINE_SIZE], line17[LINE_SIZE], line18[LINE_SIZE], line19[LINE_SIZE];
//array of pointers to store last N lines.
    char *lines[MAX_LINES] = {
        line0, line1, line2, line3, line4, line5, line6, line7, line8, line9,
        line10, line11, line12, line13, line14, line15, line16, line17, line18, line19
    };

    int line_lens[MAX_LINES] = {0};//store the length of each line.
    int current = 0;//points to current line being written.
    int total = 0;//total number of lines read from file.
    char c;
    int pos = 0;//position within the current line buffer.

    // Read file
    while (read(fd, &c, 1) > 0) {//Read file one character at a time
        if (c == '\n') {//If newline \n encountered:
            if (pos < LINE_SIZE) lines[current][pos] = '\0';//Terminate current line string with \0.
            line_lens[current] = pos;//Save line length.

            current = (current + 1) % num_lines;//Increment current in circular buffer: (current + 1) % num_lines.
            total++;//Increment total lines read.
            pos = 0;//Reset pos for next line.
        } else if (pos < LINE_SIZE - 1) {//Otherwise, store character in current line buffer.
            lines[current][pos++] = c;
        }
    }

    // Last line
    //If file does not end with newline, save the last line.
    //Increment total and move circular buffer pointer.
    if (pos > 0) {
        if (pos < LINE_SIZE) lines[current][pos] = '\0';
        line_lens[current] = pos;
        total++;
        current = (current + 1) % num_lines;
    }

    close(fd);

    // Print results
    //Determine how many lines to print (to_print) → min(total, num_lines).
    int to_print = (total < num_lines) ? total : num_lines;
    int start;
    //Determine start index:
      //If total lines read ≤ num_lines → start from 0.
      //Else → start from current in circular buffer.

    if (total <= num_lines) {
        start = 0;
    } else {
        start = current;
    }
    //Loop over to_print lines and print each.
    for (int i = 0; i < to_print; i++) {
        int idx = (start + i) % num_lines;//Use modulo % num_lines to handle circular buffer wrap-around.
        if (line_lens[idx] > 0) {
            printf("%s\n", lines[idx]);
        }
    }

    exit(0);
}
