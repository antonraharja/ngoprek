// Chapter 36 example: output to a file waits in a buffer in memory and
// reaches the file in larger pieces. fflush sends what is waiting;
// fclose sends it and closes the file. count_bytes opens the file a
// second time to see what is really in it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o buffer exercises/36/05-buffer.c
// Run:     ./buffer

#include <stdio.h>

// Returns the number of bytes in the file, or -1 if it cannot be opened.
long long count_bytes(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return -1;
    }
    long long count = 0;
    while (fgetc(in) != EOF) {
        count++;
    }
    fclose(in);
    return count;
}

int main(void) {
    const char *path = "buffer.txt";
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return 1;
    }

    fprintf(out, "First line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fflush(out);
    printf("After fflush:  %lld bytes in the file\n", count_bytes(path));

    fprintf(out, "Second line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fclose(out);
    printf("After fclose:  %lld bytes in the file\n", count_bytes(path));
    return 0;
}
