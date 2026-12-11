// Chapter 29 example: a list that grows as numbers come in. When it is
// full, realloc doubles its capacity. The result goes into a temporary
// pointer first, so the old block is not lost if realloc fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grow exercises/29/03-grow.c
// Run:     ./grow
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 4;
    size_t count = 0;
    int *numbers = malloc(capacity * sizeof *numbers);
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    int value = 0;
    printf("Type numbers, one per line. End with Ctrl+D.\n");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory; keeping what was read.");
                break;
            }
            numbers = bigger;
            capacity = new_capacity;
            printf("(capacity now %zu)\n", capacity);
        }
        numbers[count] = value;
        count++;
    }

    printf("%zu numbers:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", numbers[i]);
    }
    printf("\n");

    free(numbers);
    return 0;
}
