// Chapter 28 example: sorting strings with qsort. The compare function
// receives pointers to two elements and passes the strings to strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-strings exercises/28/08-sort-strings.c
// Run:     ./sort-strings

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// For an array of const char *: each element is a pointer, so qsort
// passes a pointer to a pointer.
int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

// For a 2D char array: each element is a row, so qsort passes the
// address of the row, which is where the string starts.
int compare_rows(const void *a, const void *b) {
    return strcmp(a, b);
}

int main(void) {
    const char *cities[] = {"Medan", "Bandung", "Surabaya", "Ambon", "Denpasar"};
    size_t city_count = sizeof(cities) / sizeof(cities[0]);
    char names[4][20] = {"Keiko", "Ana", "Mei", "Budi"};
    size_t name_count = sizeof(names) / sizeof(names[0]);

    qsort(cities, city_count, sizeof(cities[0]), compare_pointers);
    qsort(names, name_count, sizeof(names[0]), compare_rows);

    for (size_t i = 0; i < city_count; i++) {
        printf("%s ", cities[i]);
    }
    printf("\n");
    for (size_t i = 0; i < name_count; i++) {
        printf("%s ", names[i]);
    }
    printf("\n");
    return 0;
}
