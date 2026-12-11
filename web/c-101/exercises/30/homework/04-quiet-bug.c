// Homework 30, problem 4: A bug that AddressSanitizer does not see.
//
// The program should count the vowels in each word and print the total.
// Its output is wrong, and AddressSanitizer reports nothing. Compile it
// once more with -O2 added (and without -fsanitize=address) and read
// the warning. Fix the bug. The fixed program prints:
//   banana: 3
//   sky: 0
//   queue: 4
//   Total: 7
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o quiet-bug exercises/30/homework/04-quiet-bug.c
// Run:     ./quiet-bug

#include <stdio.h>
#include <string.h>

int count_vowels(const char *word) {
    int count = 0;
    for (const char *p = word; *p != '\0'; p++) {
        if (strchr("aeiou", *p) != NULL) {
            count++;
        }
    }
    return count;
}

int main(void) {
    const char *words[3] = {"banana", "sky", "queue"};
    int total;

    for (size_t i = 0; i < 3; i++) {
        int vowels = count_vowels(words[i]);
        printf("%s: %d\n", words[i], vowels);
        total += vowels;
    }
    printf("Total: %d\n", total);
    return 0;
}
