// Homework 30, problem 4 -- solution.
//
// total was never given a first value, so the sum started from whatever
// was in its memory. Reading an uninitialised variable is not a memory
// access outside a block, so AddressSanitizer does not report it. GCC
// sees it only with -O2: 'total' is used uninitialized. The fix is to
// start the sum at 0.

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
    int total = 0;

    for (size_t i = 0; i < 3; i++) {
        int vowels = count_vowels(words[i]);
        printf("%s: %d\n", words[i], vowels);
        total += vowels;
    }
    printf("Total: %d\n", total);
    return 0;
}
