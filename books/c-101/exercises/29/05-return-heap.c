// Chapter 29 example: functions that return memory from the heap. The
// block stays alive after the function returns; the caller owns it and
// must free it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-heap exercises/29/05-return-heap.c
// Run:     ./return-heap

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new array of count numbers starting at first, or NULL.
// The caller must free it.
int *make_range(int first, size_t count) {
    int *values = malloc(count * sizeof *values);
    if (values == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        values[i] = first + (int) i;
    }
    return values;
}

// Returns a new string with text written times times, or NULL.
// The caller must free it.
char *repeat(const char *text, size_t times) {
    size_t length = strlen(text);
    char *result = malloc(length * times + 1);     // + 1 for the '\0'
    if (result == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < times; i++) {
        memcpy(result + i * length, text, length);
    }
    result[length * times] = '\0';
    return result;
}

int main(void) {
    int *range = make_range(10, 5);
    char *line = repeat("=-", 12);
    if (range == NULL || line == NULL) {
        puts("Not enough memory.");
        free(range);
        free(line);
        return 1;
    }

    puts(line);
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", range[i]);
    }
    printf("\n");
    puts(line);

    free(range);
    free(line);
    return 0;
}
