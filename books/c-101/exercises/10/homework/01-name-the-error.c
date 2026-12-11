// Homework 10, problem 1.
// Compile it, read the first error, and write which error from this
// chapter it is in a comment at the bottom. Then fix it so it greets
// Keiko.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name exercises/10/homework/01-name-the-error.c
// Run:     .\name.exe

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}
