//add takes two integers as command-line arguments, adds them together, and prints the result.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    // Help feature
    //If the user types ? → prints usage instructions and exits.
    if(argc == 2 && argv[1][0] == '?' && argv[1][1] == '\0') {
        printf("Usage: add number1 number2\n");
        printf("Add two integers and print the result.\n");
        exit(0);
    }

    // Check number of parameters
    if(argc != 3) { //program requires exactly two arguments (number1 and number2).
        printf("Error: Invalid number of parameters\n");
        printf("Usage: add number1 number2\n");
        printf("Use 'add ?' for help\n");
        exit(1);
    }

    // atoi Convert arguments to integers
    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);

    // Calculate sum
    int total = num1 + num2;

    // Print result
    printf("%d + %d = %d\n", num1, num2, total);

    exit(0);
}
