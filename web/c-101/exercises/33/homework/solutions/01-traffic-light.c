// Homework 33, problem 1 -- solution.
//
// Each function is one switch over the enum, with a case for every light
// and no default. The return after the switch is only reached with a
// value that is not a light. If a fourth light is added to the enum,
// GCC names every switch that needs a new case.

#include <stdio.h>

enum light { RED, GREEN, YELLOW };

enum light next_light(enum light current) {
    switch (current) {
    case RED:
        return GREEN;
    case GREEN:
        return YELLOW;
    case YELLOW:
        return RED;
    }
    return RED;
}

const char *light_name(enum light current) {
    switch (current) {
    case RED:
        return "red";
    case GREEN:
        return "green";
    case YELLOW:
        return "yellow";
    }
    return "unknown";
}

int light_seconds(enum light current) {
    switch (current) {
    case RED:
        return 30;
    case GREEN:
        return 25;
    case YELLOW:
        return 5;
    }
    return 0;
}

int main(void) {
    enum light current = RED;
    int total = 0;

    for (int i = 0; i < 5; i++) {
        printf("%-6s for %d seconds\n", light_name(current), light_seconds(current));
        total += light_seconds(current);
        current = next_light(current);
    }
    printf("Total: %d seconds\n", total);
    return 0;
}
