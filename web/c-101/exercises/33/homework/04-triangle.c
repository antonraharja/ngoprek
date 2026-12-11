// Homework 33, problem 4: Add a triangle.
//
// Add a third kind of shape: a triangle with a base and a height, whose
// area is base * height / 2. Start by adding SHAPE_TRIANGLE to the enum
// and compile: the warnings list every switch that needs a new case.
// Then add struct triangle, a union member, the cases, and replace the
// third shape in main with a triangle of base 4.0 and height 3.0:
//   circle, radius 1.0: area 3.14
//   rectangle, 3.0 x 2.0: area 6.00
//   triangle, base 4.0, height 3.0: area 6.00
//   Total area: 15.14
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o triangle exercises/33/homework/04-triangle.c
// Run:     ./triangle

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    }
    return 0.0;
}

void print_shape(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        printf("circle, radius %.1f", s->circle.radius);
        break;
    case SHAPE_RECTANGLE:
        printf("rectangle, %.1f x %.1f", s->rectangle.width, s->rectangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 2.5}},  // TODO: a triangle
    };

    double total = 0.0;
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
        total += shape_area(&shapes[i]);
    }
    printf("Total area: %.2f\n", total);
    return 0;
}
