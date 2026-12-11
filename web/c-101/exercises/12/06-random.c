// Chapter 12 example: random numbers with rand and srand.
// Run it several times: the numbers change each second.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o random exercises/12/06-random.c
// Run:     .\random.exe

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));          // seed once, at the start

    printf("rand():          %d\n", rand());
    printf("RAND_MAX:        %d\n", RAND_MAX);
    printf("die (1 to 6):    %d\n", rand() % 6 + 1);
    printf("1 to 100:        %d\n", rand() % 100 + 1);
    return 0;
}
