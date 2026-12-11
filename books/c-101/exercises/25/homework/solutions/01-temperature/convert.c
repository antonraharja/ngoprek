// Homework 25, problem 1 -- solution.
//
// Each function is one formula. The numbers are written as 9.0, 5.0 and
// 32.0, so every step is done in double; with 9 / 5 in int the result
// would be 1.

#include "convert.h"

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}
