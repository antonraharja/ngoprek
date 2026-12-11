// Homework 19, problem 1: Rectangle.
//
// Ask for a width and a height on one line, such as 5 3. Read the line
// with fgets and take the two numbers out of it with sscanf. Then print
// a rectangle of # that many characters wide and that many rows tall:
//   #####
//   #####
//   #####
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o rectangle exercises/19/homework/01-rectangle.c
// Run:     ./rectangle

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    // TODO: write the nested loops here, in place of this placeholder line:
    printf("TODO: %d by %d\n", width, height);
    return 0;
}
