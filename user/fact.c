/*fact program calculates the factorial of a non-negative integer provided as a command-line argument.
If the input number is negative → error.
If the input is non-numeric → error.
Supports fact ? for help.*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int string_to_int(char *str) {
    int result = 0; //store final integer value
    int sign = 1; // track loop
    int i = 0; // position in the string

    // Check for negative sign
    if(str[0] == '-') { //Checks if the first character is '-'.
        sign = -1; //If yes -> the number is negative (sign = -1).
        i = 1; //Start parsing digits from index 1 instead of 0
    }

    // Convert each digit
    for(; str[i] != '\0'; i++) { //Loops through each character of the string until the end
        if(str[i] < '0' || str[i] > '9') { //Checks if the character is a digit '0' to '9'
            return 0; // If not → returns 0 as an error
        }
        result = result * 10 + (str[i] - '0');
    }

    return result * sign; //Applies the sign (+ or -) and returns the integer
}

int main(int argc, char *argv[])
{
    // Help feature
    //If user types ? → prints usage instructions and exits.
    if(argc == 2 && argv[1][0] == '?' && argv[1][1] == '\0') {
        printf("Usage: fact <number>\n");
        printf("Calculate factorial of a non-negative integer.\n");
        exit(0);
    }

    // Check number of parameters
    if(argc != 2) { //Must have exactly one argument
        printf("Error: Invalid number of parameters\n");
        printf("You can only get the factorial of a single number\n");
        printf("Usage: fact <number>\n");
        printf("Use 'fact ?' for help\n");
        exit(1);
    }

    // Use custom conversion to properly detect negative numbers
    int n = string_to_int(argv[1]);

    // Check if conversion failed or number is negative
    //Factorial is undefined for negative numbers → print error.
    if(n < 0) {
        printf("Error: Factorial is not defined for negative numbers\n");
        exit(1);
    }

    // Check if input was invalid (like non-numeric)
    if(n == 0) {
        // Verify if the original argument was actually "0" or invalid
        if(argv[1][0] != '0' || argv[1][1] != '\0') {
            printf("Error: Invalid number '%s'\n", argv[1]);
            exit(1);
        }
    }

    // Calculate factorial
    unsigned long result = 1; //Uses unsigned long to store large results.
    for(int i = 1; i <= n; i++) {
        result *= i;
    }

    // Print factorial result
    printf("%d! = %lu\n", n, result);

    exit(0);
}
