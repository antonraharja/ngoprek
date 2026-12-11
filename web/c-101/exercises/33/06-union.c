// Chapter 33 example: the members of a union share the same memory. A
// union is as large as its largest member, and only the member written
// last holds a meaningful value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o union exercises/33/06-union.c
// Run:     ./union

#include <stdio.h>

union number {
    int whole;
    double real;
};

struct both {
    int whole;
    double real;
};

int main(void) {
    printf("sizeof(union number) = %zu\n", sizeof(union number));
    printf("sizeof(struct both)  = %zu\n", sizeof(struct both));

    union number n;
    n.whole = 42;
    printf("whole = %d\n", n.whole);

    n.real = 3.14;                      // overwrites the bytes of whole
    printf("real  = %.2f\n", n.real);
    printf("whole = %d (meaningless: these are bytes of 3.14)\n", n.whole);

    printf("&n.whole = %p\n", (void *) &n.whole);
    printf("&n.real  = %p\n", (void *) &n.real);
    return 0;
}
