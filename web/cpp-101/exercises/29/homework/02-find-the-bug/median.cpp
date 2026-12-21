#include "median.h"

#include <cstddef>

double median(std::vector<double> values) {
    const std::size_t middle = values.size() / 2;
    return values[middle];
}
