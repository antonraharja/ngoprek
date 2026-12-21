#include "report.h"

#include "helpers.h"

#include <iostream>

void report(int value) {
    std::cout << value << " doubled is " << twice(value) << "\n";
}
