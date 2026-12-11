// Chapter 33 example: a tagged union. The enum member kind says which
// member of the union holds the value, and every function checks kind
// before it reads the union.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o tagged-union exercises/33/07-tagged-union.c
// Run:     ./tagged-union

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
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 2.5}},
    };

    printf("sizeof(struct shape) = %zu\n", sizeof(struct shape));
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
    }
    return 0;
}
