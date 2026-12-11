// Homework 31, problem 1 -- solution.
//
// Each function takes the rectangle by value: it only reads the two
// members. scaled changes its own copy and returns it, so the caller's
// rectangle stays as it was. same_size compares member by member,
// because == does not work on structs.

#include <stdbool.h>
#include <stdio.h>

struct rectangle {
    int width;
    int height;
};

int area(struct rectangle r) {
    return r.width * r.height;
}

int perimeter(struct rectangle r) {
    return 2 * (r.width + r.height);
}

// Returns r with both sides multiplied by factor.
struct rectangle scaled(struct rectangle r, int factor) {
    r.width *= factor;
    r.height *= factor;
    return r;
}

bool same_size(struct rectangle a, struct rectangle b) {
    return a.width == b.width && a.height == b.height;
}

void print_rectangle(struct rectangle r) {
    printf("%d x %d: area %d, perimeter %d\n", r.width, r.height, area(r), perimeter(r));
}

int main(void) {
    struct rectangle small = {.width = 3, .height = 4};
    struct rectangle big = scaled(small, 2);
    struct rectangle other = {.width = 6, .height = 8};

    print_rectangle(small);
    print_rectangle(big);

    bool small_big = same_size(small, big);
    bool big_other = same_size(big, other);
    printf("small and big same size: %d\n", small_big);
    printf("big and other same size: %d\n", big_other);
    return 0;
}
