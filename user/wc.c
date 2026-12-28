/*The program is an enhanced version of the wc (word count) command for xv6. It counts:
Lines  -l
Words  -w
Characters  -c
Longest line length -L*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512]; //buuffer to read 512 byte at time

struct counts {
    int lines;
    int words;
    int chars;
    int longest;
};

void
//Function to count lines, words, characters, longest line in a file.
wc(int fd, char *name, struct counts *cnt, int show_lines, int show_words, int show_chars, int show_longest)
{ //fd → file descriptor, name → file name, cnt → total counts (used for multiple files), show_lines, show_words, show_chars, show_longest → flags
    int i, n;
    int l, w, c, inword;
    int current_line_len = 0;
    int longest_line = 0;

    l = w = c = 0;
    inword = 0;
    while((n = read(fd, buf, sizeof(buf))) > 0){//Read the file in chunks (512 bytes)
        for(i=0; i<n; i++){ //Loop through each byte:
            c++; //increment character count
            current_line_len++;//current line length

            if(buf[i] == '\n') { //If we reach newline \n
                l++;//Increment line count
                if(current_line_len > longest_line) {
                    longest_line = current_line_len;//Update longest line if current line is longer
                }
                current_line_len = 0;//Reset current_line_len for next line
            }

            if(strchr(" \r\t\n\v", buf[i]))//If current char is space/tab/newline -> set inword=0
                inword = 0;

            //If it's a non-space and inword==0 -> start of a new word
            else if(!inword){
                w++;//increment w
                inword = 1;//set inword=1
            }
        }
    }

    // Check last line
    //Handles last line if it doesn't end with \n.
    if(current_line_len > longest_line) {
        longest_line = current_line_len;
    }

    if(n < 0){//Error handling if read fails.
        printf("wc: read error\n");
        exit(1);
    }

    // Update totals counts for multiple files.
    cnt->lines += l;
    cnt->words += w;
    cnt->chars += c;
    if(longest_line > cnt->longest) cnt->longest = longest_line;

    //Print counts based on selected flags.
    if(show_lines) printf("%d ", l);
    if(show_words) printf("%d ", w);
    if(show_chars) printf("%d ", c);
    if(show_longest) printf("%d ", longest_line);
    printf("%s\n", name);
}

int
main(int argc, char *argv[])
{
    //Initialize flags and total structure.
    int fd, i;
    int show_lines = 0, show_words = 0, show_chars = 0, show_longest = 0;
    int file_count = 0;
    struct counts total = {0, 0, 0, 0};

    // Help feature
    //Print help message when user types wc ?.
    if(argc == 2 && argv[1][0] == '?' && argv[1][1] == '\0') {
        printf("Usage: wc [OPTIONS] [FILE]...\n");
        printf("Count lines, words, characters, and longest line in FILE(s).\n");
        printf("Options:\n");
        printf("  -l    count lines only\n");
        printf("  -w    count words only\n");
        printf("  -c    count characters only\n");
        printf("  -L    longest line length\n");
        printf("If no flags specified, shows lines, words, and characters\n");
        exit(0);
    }

    // Parse flags
    for(i = 1; i < argc; i++) {//Loop through all arguments passed to the program.
        if(argv[i][0] == '-') {//Check if the argument starts with - ->it is a flag.
            for(int j = 1; argv[i][j] != '\0'; j++) {// loop each charc in flag
                switch(argv[i][j]) {//Match the flag character to the type of count to show
                    case 'l': show_lines = 1; break;
                    case 'w': show_words = 1; break;
                    case 'c': show_chars = 1; break;
                    case 'L': show_longest = 1; break;
                    default:// flag unkonwn print error and prevent invalid input
                        printf("wc: invalid option -- '%c'\n", argv[i][j]);
                        exit(1);
                }
            }
        } else {
            file_count++;
        }
    }

    // Default: show lines, words, characters
    //Longest line (-L) is not shown by default, only if requested
    if(!show_lines && !show_words && !show_chars && !show_longest) {
        show_lines = show_words = show_chars = 1;
    }

    if(file_count == 0) {//Ensure that user has specified at least one file.
        printf("wc: no files specified\n");
        exit(1);
    }

    // Process files
    for(i = 1; i < argc; i++) { // loop all arguments agian
        if(argv[i][0] == '-') continue;//  Skip flag arguments

        if((fd = open(argv[i], O_RDONLY)) < 0){//open the file in read-only mode. If opening fails, print error
            printf("wc: cannot open %s\n", argv[i]);
            exit(1);
        }
        //Call the wc function to count...,..,..
        wc(fd, argv[i], &total, show_lines, show_words, show_chars, show_longest);
        close(fd);
    }

    // Show total for multiple files
    if(file_count > 1) {// law aktar men file processed
    //print cumulative totals for all files.. only print  counts corresponding to enabled flags
        if(show_lines) printf("%d ", total.lines);
        if(show_words) printf("%d ", total.words);
        if(show_chars) printf("%d ", total.chars);
        if(show_longest) printf("%d ", total.longest);
        printf("total\n");// total update inside wc call as files
    }

    exit(0);
}
