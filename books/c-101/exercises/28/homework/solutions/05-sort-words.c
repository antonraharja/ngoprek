// Homework 28, challenge -- solution.
//
// in_word says whether the previous character belonged to a word. A
// word starts at a character that is not a space after a space (or at
// the start); its address goes into words. Every space becomes '\0',
// which ends the word before it. The pointers point into line, so line
// must stay alive while words is used. qsort moves only the pointers.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_words(const void *a, const void *b) {
    char *const *left = a;
    char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char line[100] = "";
    char *words[20] = {NULL};
    const size_t CAPACITY = sizeof(words) / sizeof(words[0]);
    size_t count = 0;

    printf("Line: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool in_word = false;
    for (char *p = line; *p != '\0'; p++) {
        if (*p == ' ') {
            *p = '\0';
            in_word = false;
        } else if (!in_word) {
            if (count == CAPACITY) {
                puts("Too many words.");
                break;
            }
            words[count] = p;
            count++;
            in_word = true;
        }
    }

    qsort(words, count, sizeof(words[0]), compare_words);

    printf("%zu words:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
    return 0;
}
