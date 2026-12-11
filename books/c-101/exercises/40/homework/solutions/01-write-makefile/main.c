// Homework 40, problem 1 -- solution: main.c, unchanged.
// Compile: cd exercises/40/homework/solutions/01-write-makefile && make
// Run:     printf '0 0 3 4\n' | ./distance

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "geometry.h"

int main(void) {
    char line[50] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        struct point a = {0};
        struct point b = {0};
        if (sscanf(line, "%lf %lf %lf %lf", &a.x, &a.y, &b.x, &b.y) != 4) {
            fprintf(stderr, "distance: need four numbers: [%s]\n", line);
            continue;
        }
        struct point middle = point_midpoint(a, b);
        printf("distance %.2f, middle (%.2f, %.2f)\n",
               point_distance(a, b), middle.x, middle.y);
    }
    return EXIT_SUCCESS;
}
