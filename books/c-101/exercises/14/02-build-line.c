// Chapter 14 example: building a line of text with snprintf.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o buildline exercises/14/02-build-line.c
// Run:     .\buildline.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[] = "Keiko";
    int level = 7;
    double hp = 95.5;
    char grade = 'A';
    int progress = 80;
    int id = 42;

    char line[64];
    snprintf(line, sizeof(line), "%-6s lvl %2d | %.1f HP | grade %c | %d%%",
             name, level, hp, grade, progress);
    puts(line);
    printf("(%zu characters)\n", strlen(line));

    char code[16];
    snprintf(code, sizeof(code), "ID-%04d", id);    // 0 pads with zeros
    puts(code);
    return 0;
}
