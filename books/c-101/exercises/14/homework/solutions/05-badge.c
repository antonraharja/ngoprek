// Homework 14, challenge -- solution.
//
// toupper on positions 0, 1 and 2 gives the three letters; %c prints
// each one. %03d pads the number with zeros to three digits.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "keiko";
    int number = 42;
    char badge[16] = "";

    snprintf(badge, sizeof(badge), "%c%c%c-%03d",
             toupper(first[0]), toupper(first[1]), toupper(first[2]), number);
    printf("%s (%zu characters)\n", badge, strlen(badge));
    return 0;
}
