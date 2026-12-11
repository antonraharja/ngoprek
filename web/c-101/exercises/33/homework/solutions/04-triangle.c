// Homework 33, problem 4 -- solution.
//
// Adding SHAPE_TRIANGLE to the enum first, before anything else, made
// GCC print "enumeration value 'SHAPE_TRIANGLE' not handled in switch"
// for shape_area and for print_shape: a list of every place to change.
// Then struct triangle, the union member, the two cases and the new
// shape in main.

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE, SHAPE_TRIANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct triangle {
    double base;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
        struct triangle triangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    case SHAPE_TRIANGLE:
        return s->triangle.base * s->triangle.height / 2;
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
    case SHAPE_TRIANGLE:
        printf("triangle, base %.1f, height %.1f", s->triangle.base, s->triangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_TRIANGLE, .triangle = {.base = 4.0, .height = 3.0}},
    };

    double total = 0.0;
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
        total += shape_area(&shapes[i]);
    }
    printf("Total area: %.2f\n", total);
    return 0;
}
