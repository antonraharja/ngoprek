// Homework 10, problem 1 -- solution.
//
// Fix: added #include <stdio.h>.

#include <stdio.h>

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}

// error: implicit declaration of function 'printf'
// Cause: #include <stdio.h> was missing.
