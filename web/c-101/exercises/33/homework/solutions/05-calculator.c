// Homework 33, challenge -- solution.
//
// The operations are an enum, and two tables indexed by it hold the
// symbol and the function of each one. find_operation turns a symbol
// into an enum value by searching the symbol table; main then calls the
// function from the other table through an operation_fn. Division is
// the only operation that needs a check before the call, so it is the
// only place that names OP_DIVIDE.

#include <stdbool.h>
#include <stdio.h>

typedef int (*operation_fn)(int a, int b);

enum operation { OP_ADD, OP_SUBTRACT, OP_MULTIPLY, OP_DIVIDE, OPERATION_COUNT };

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}

static const char OPERATION_SYMBOLS[OPERATION_COUNT] = {
    [OP_ADD] = '+',
    [OP_SUBTRACT] = '-',
    [OP_MULTIPLY] = '*',
    [OP_DIVIDE] = '/',
};

static const operation_fn OPERATIONS[OPERATION_COUNT] = {
    [OP_ADD] = add,
    [OP_SUBTRACT] = subtract,
    [OP_MULTIPLY] = multiply,
    [OP_DIVIDE] = divide,
};

// Finds the operation for symbol. Returns false if there is none.
bool find_operation(char symbol, enum operation *op) {
    for (enum operation o = OP_ADD; o < OPERATION_COUNT; o++) {
        if (OPERATION_SYMBOLS[o] == symbol) {
            *op = o;
            return true;
        }
    }
    return false;
}

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char symbol = ' ';
    enum operation op = OP_ADD;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %c %d", &a, &symbol, &b) != 3) {
            puts("Write: number operator number");
            continue;
        }
        if (!find_operation(symbol, &op)) {
            printf("Unknown operator '%c'.\n", symbol);
            continue;
        }
        if (op == OP_DIVIDE && b == 0) {
            puts("Cannot divide by zero.");
            continue;
        }
        printf("%d %c %d = %d\n", a, symbol, b, OPERATIONS[op](a, b));
    }
    return 0;
}
