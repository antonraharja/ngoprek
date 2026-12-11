// Homework 40, problem 5: the rpn module. It uses the stack module for
// the numbers and parse_int for the words that are numbers.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "parse.h"
#include "rpn.h"
#include "stack.h"

#define WORD_SIZE 20

// Applies op to left and right. Returns false for division by zero.
static bool apply(char op, int left, int right, int *value) {
    switch (op) {
    case '+':
        *value = left + right;
        break;
    case '-':
        *value = left - right;
        break;
    case '*':
        *value = left * right;
        break;
    case '/':
        if (right == 0) {
            return false;
        }
        *value = left / right;
        break;
    default:
        return false;
    }
    return true;
}

// Handles one word: a number is pushed, an operator pops two numbers
// and pushes the result.
static bool eval_word(struct stack *numbers, const char *word) {
    int number = 0;
    if (parse_int(word, &number)) {
        return stack_push(numbers, number);
    }
    if (strlen(word) != 1 || strchr("+-*/", word[0]) == NULL) {
        return false;
    }

    int right = 0;
    int left = 0;
    if (!stack_pop(numbers, &right) || !stack_pop(numbers, &left)) {
        return false;
    }
    int value = 0;
    if (!apply(word[0], left, right, &value)) {
        return false;
    }
    return stack_push(numbers, value);
}

bool rpn_eval(const char *expression, int *result) {
    struct stack *numbers = stack_new();
    if (numbers == NULL) {
        return false;
    }

    bool ok = true;
    const char *start = expression;
    while (ok) {
        const char *space = strchr(start, ' ');
        size_t length = strlen(start);
        if (space != NULL) {
            length = (size_t) (space - start);
        }

        if (length >= WORD_SIZE) {
            ok = false;
        } else if (length > 0) {
            char word[WORD_SIZE] = "";
            snprintf(word, sizeof word, "%.*s", (int) length, start);
            ok = eval_word(numbers, word);
        }

        if (space == NULL) {
            break;
        }
        start = space + 1;
    }

    int value = 0;
    if (ok && stack_count(numbers) == 1 && stack_pop(numbers, &value)) {
        *result = value;
    } else {
        ok = false;
    }
    stack_free(numbers);
    return ok;
}
