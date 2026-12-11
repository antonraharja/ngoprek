// Homework 28, problem 4: Settings line.
//
// A line holds settings separated by ';', each written key=value.
// Split it with strchr, without strtok and without changing the line.
// Print each setting as key -> value. Skip empty fields. For a field
// without '=', print "no value: " and the field. For the line below:
//   name -> Budi
//   level -> 3
//   class -> mage
//   no value: color
//   home -> Bandung
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o settings exercises/28/homework/04-settings.c
// Run:     ./settings

#include <stdio.h>
#include <string.h>

// TODO: write a function that prints one field, given a pointer to its
// start and its length. Print parts with %.*s and an int length. A
// field does not end with '\0', so look for '=' in it with
// memchr(start, '=', length), which stops after length characters;
// strchr would run on into the next fields.

int main(void) {
    const char *line = "name=Budi;level=3;class=mage;;color;home=Bandung";

    // TODO: walk through the fields with strchr(start, ';').
    printf("TODO: %s\n", line);
    return 0;
}
