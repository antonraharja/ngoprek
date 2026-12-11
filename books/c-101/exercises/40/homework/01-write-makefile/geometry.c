// Homework 40, problem 1: the geometry module. It uses sqrt from
// <math.h>, so the program must be linked with -lm.

#include <math.h>

#include "geometry.h"

double point_distance(struct point a, struct point b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

struct point point_midpoint(struct point a, struct point b) {
    struct point middle = {
        .x = (a.x + b.x) / 2,
        .y = (a.y + b.y) / 2,
    };
    return middle;
}
