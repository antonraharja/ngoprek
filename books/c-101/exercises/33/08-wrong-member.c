// Chapter 33 example: this program has a bug on purpose. make_square
// fills in the rectangle member but sets kind to SHAPE_CIRCLE, so
// shape_area reads the width as a radius. Neither GCC nor
// AddressSanitizer reports it: the bytes are there, they only mean
// something else.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o wrong-member exercises/33/08-wrong-member.c
// Run:     ./wrong-member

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

struct shape make_square(double side) {
    struct shape s = {
        .kind = SHAPE_CIRCLE,           // BUG: should be SHAPE_RECTANGLE
        .rectangle = {.width = side, .height = side},
    };
    return s;
}

int main(void) {
    struct shape square = make_square(2.0);
    printf("Area of a 2 x 2 square: %.2f\n", shape_area(&square));
    return 0;
}
