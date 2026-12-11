// Chapter 15 example: read one line, then take two numbers from it with sscanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-size exercises/15/06-sscanf.c
// Run:     .\read-size.exe

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("A %d by %d room has an area of %d.\n", width, height, width * height);
    return 0;
}
