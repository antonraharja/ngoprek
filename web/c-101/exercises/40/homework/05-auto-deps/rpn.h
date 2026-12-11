// Homework 40, problem 5: the interface of the rpn module.

#ifndef RPN_H
#define RPN_H

#include <stdbool.h>

// Evaluates an expression in reverse Polish notation: whole numbers and
// the operators + - * /, separated by spaces, where each operator works
// on the two numbers before it. "3 4 + 2 *" is (3 + 4) * 2 = 14.
// Stores the value in *result. Returns false, and leaves *result
// unchanged, when a word is neither a whole number nor an operator, an
// operator finds fewer than two numbers, the expression divides by
// zero, does not end with exactly one number, or there is not enough
// memory.
bool rpn_eval(const char *expression, int *result);

#endif
