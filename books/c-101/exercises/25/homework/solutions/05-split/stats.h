// Homework 25, challenge -- solution: the header of the stats module.
//
// main uses four functions, so they are the public part. sum is only
// used by average, so it is not here.

#ifndef STATS_H
#define STATS_H

#include <stddef.h>

int lowest(const int values[], size_t count);
int highest(const int values[], size_t count);
double average(const int values[], size_t count);
void print_values(const char label[], const int values[], size_t count);

#endif
