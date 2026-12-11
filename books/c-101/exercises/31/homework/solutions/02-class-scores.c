// Homework 31, problem 2 -- solution.
//
// One array of struct student replaces a names array and a 2D scores
// array. student_average gets one whole student by value and reads its
// scores array. The best student is found by index, as in Chapter 23,
// comparing the averages.

#include <stdio.h>

struct student {
    char name[20];
    int scores[3];
};

double student_average(struct student s) {
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        total += s.scores[i];
    }
    return total / 3.0;
}

int main(void) {
    struct student class[4] = {
        {"Ana", {78, 85, 91}},
        {"Budi", {64, 70, 58}},
        {"Keiko", {88, 92, 95}},
        {"Mei", {90, 72, 81}},
    };
    size_t count = sizeof(class) / sizeof(class[0]);

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        double average = student_average(class[i]);
        printf("%-6s %3d %3d %3d  average %.1f\n", class[i].name, class[i].scores[0],
               class[i].scores[1], class[i].scores[2], average);
        if (average > student_average(class[best])) {
            best = i;
        }
    }
    printf("Best: %s\n", class[best].name);
    return 0;
}
