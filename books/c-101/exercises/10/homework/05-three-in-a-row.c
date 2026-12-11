// Homework 10, challenge. Three bugs: a missing semicolon, an
// unfinished string, and a misspelled main. Fix them one at a time,
// compiling after each fix, until the program prints:
//   Starting up
//   Working
//   done
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o three exercises/10/homework/05-three-in-a-row.c
// Run:     .\three.exe

#include <stdio.h>

int mian(void) {
    puts("Starting up")
    puts("Working");
    puts("done);
    return 0;
}
