// Homework 28, problem 2 -- solution.
//
// strrchr finds the last '.'. Two cases have no extension: no '.' at
// all (NULL), and a '.' at position 0 (dot == filename). In both, the
// function returns filename + strlen(filename), the address of the '\0',
// which is an empty string.

#include <stdio.h>
#include <string.h>

const char *extension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (dot == NULL || dot == filename) {
        return filename + strlen(filename);
    }
    return dot + 1;
}

int main(void) {
    const char *files[] = {"notes.txt", "archive.tar.gz", "README", ".bashrc", "photo."};
    size_t count = sizeof(files) / sizeof(files[0]);

    for (size_t i = 0; i < count; i++) {
        printf("%s -> [%s]\n", files[i], extension(files[i]));
    }
    return 0;
}
