// Homework 40, problem 2: the interface of the bar module.

#ifndef BAR_H
#define BAR_H

// The number of characters of a full bar.
#define BAR_WIDTH 20

// Prints label, a bar of # characters whose length is value out of max,
// scaled to BAR_WIDTH, and the value. max must be greater than 0.
void bar_print(const char *label, int value, int max);

#endif
