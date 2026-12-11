// Homework 16, challenge -- solution.
//
// One sscanf takes all three parts. The space before %c in the
// format skips any spaces before the operator. The switch picks the
// operation; inside the / and % cases an if checks the divisor first,
// because dividing an int by zero stops the program.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char op = ' ';

    printf("Calculation: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %c %d", &a, &op, &b) != 3) {
        puts("Type a number, an operator and a number, such as 12 / 4.");
    } else {
        switch (op) {
        case '+':
            printf("%d + %d = %d\n", a, b, a + b);
            break;
        case '-':
            printf("%d - %d = %d\n", a, b, a - b);
            break;
        case '*':
            printf("%d * %d = %d\n", a, b, a * b);
            break;
        case '/':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d / %d = %d\n", a, b, a / b);
            }
            break;
        case '%':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d %% %d = %d\n", a, b, a % b);
            }
            break;
        default:
            printf("Unknown operator '%c'.\n", op);
            break;
        }
    }
    return 0;
}
