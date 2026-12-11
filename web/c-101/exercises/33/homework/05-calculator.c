// Homework 33, challenge: A calculator with tables.
//
// Read lines such as "7 * 6" until the end of input, and print the
// result of each. Write the operations as:
//   typedef int (*operation_fn)(int a, int b);
//   enum operation { OP_ADD, OP_SUBTRACT, OP_MULTIPLY, OP_DIVIDE, OPERATION_COUNT };
// a function for each operation, a table of symbols ('+', '-', '*', '/')
// and a table of operation_fn, both indexed by the enum, and
//   bool find_operation(char symbol, enum operation *op)
// which searches the symbol table. main must not contain a switch or an
// if-chain over the symbols. Read each line with
// sscanf(line, "%d %c %d", ...). For the input
//   printf '7 * 6\n10 / 4\n5 ^ 2\n8 / 0\nhello\n3 - 9\n' | ./calculator
// the program prints:
//   7 * 6 = 42
//   10 / 4 = 2
//   Unknown operator '^'.
//   Cannot divide by zero.
//   Write: number operator number
//   3 - 9 = -6
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calculator exercises/33/homework/05-calculator.c
// Run:     ./calculator
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>

// TODO: operation_fn, enum operation, the four functions, the two
// tables and find_operation.

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        // TODO: read a, the symbol and b; find the operation; check for
        // division by zero; print the result.
    }
    puts("TODO: replace this line");
    return 0;
}
