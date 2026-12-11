// Homework 14, problem 3 -- solution.
//
// Predictions:
//   cat vs cat: zero, the strings are equal.
//   bat vs cat: negative, 'b' comes before 'c'.
//   dog vs cat: positive, 'd' comes after 'c'.

#include <stdio.h>
#include <string.h>

int main(void) {
    char cat[] = "cat";
    char cat2[] = "cat";
    char bat[] = "bat";
    char dog[] = "dog";

    printf("cat vs cat: %d\n", strcmp(cat, cat2));
    printf("bat vs cat: %d\n", strcmp(bat, cat));
    printf("dog vs cat: %d\n", strcmp(dog, cat));
    return 0;
}
