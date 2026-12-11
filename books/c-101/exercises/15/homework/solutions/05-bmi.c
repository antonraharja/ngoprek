// Homework 15, challenge -- solution.
//
// The name is read as text and cleaned with strcspn. Height and weight
// are decimals, so they are converted with atof into doubles.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char line[50] = "";

    printf("Name:             ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Height in metres: ");
    fgets(line, sizeof line, stdin);
    double height = atof(line);

    printf("Weight in kg:     ");
    fgets(line, sizeof line, stdin);
    double weight = atof(line);

    double bmi = weight / (height * height);
    printf("%s, your BMI is %.1f\n", name, bmi);
    return 0;
}
