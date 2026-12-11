// Homework 26, challenge -- solution.
//
// count is the number of values on the stack and also the index where
// the next push goes. push and pop change the caller's count through
// the pointer; pop hands the value out through a second pointer, so
// the return value is free to say whether it worked.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_stack(const int values[], size_t count) {
    printf("Stack:");
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf(" (%zu)\n", count);
}

bool push(int values[], size_t *count, size_t capacity, int value) {
    if (*count == capacity) {
        return false;
    }
    values[*count] = value;
    (*count)++;
    return true;
}

bool pop(int values[], size_t *count, int *value) {
    if (*count == 0) {
        return false;
    }
    (*count)--;
    *value = values[*count];
    return true;
}

int main(void) {
    int stack[4] = {0};
    const size_t CAPACITY = sizeof(stack) / sizeof(stack[0]);
    size_t count = 0;
    char line[50] = "";

    printf("A stack of up to %zu numbers.\n", CAPACITY);
    while (true) {
        printf("> ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }

        int value = 0;
        if (sscanf(line, "push %d", &value) == 1) {
            if (!push(stack, &count, CAPACITY, value)) {
                puts("Stack is full.");
            }
        } else if (strcmp(line, "pop") == 0) {
            if (pop(stack, &count, &value)) {
                printf("Popped %d\n", value);
            } else {
                puts("Stack is empty.");
            }
        } else if (strcmp(line, "show") == 0) {
            print_stack(stack, count);
        } else {
            puts("Unknown command.");
        }
    }

    print_stack(stack, count);
    return 0;
}
