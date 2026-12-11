// Homework 40, problem 1: the interface of the geometry module.

#ifndef GEOMETRY_H
#define GEOMETRY_H

// A point in the plane. Small and plain, so it is passed by value.
struct point {
    double x;
    double y;
};

// Returns the straight-line distance between a and b.
double point_distance(struct point a, struct point b);

// Returns the point halfway between a and b.
struct point point_midpoint(struct point a, struct point b);

#endif
