// Homework 33, problem 1: Traffic light.
//
// A traffic light goes red, green, yellow, red, ... Using the enum
// below, write three functions, each with one switch that has a case
// for every light and no default:
//   enum light next_light(enum light current)  -- the light after current
//   const char *light_name(enum light current) -- "red", "green", "yellow"
//   int light_seconds(enum light current)      -- red 30, green 25, yellow 5
// Starting at RED, print five steps and the total time:
//   red    for 30 seconds
//   green  for 25 seconds
//   yellow for 5 seconds
//   red    for 30 seconds
//   green  for 25 seconds
//   Total: 115 seconds
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o traffic-light exercises/33/homework/01-traffic-light.c
// Run:     ./traffic-light

#include <stdio.h>

enum light { RED, GREEN, YELLOW };

// TODO: next_light, light_name and light_seconds.

int main(void) {
    // TODO: start at RED, print five steps, then the total.
    puts("TODO: replace this line");
    return 0;
}
