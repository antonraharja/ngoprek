// A very small test helper.
#pragma once

#include <iostream>
#include <source_location>

inline int failures = 0;

inline void check(bool condition,
                  std::source_location where = std::source_location::current()) {
    if (!condition) {
        ++failures;
        std::cerr << where.file_name() << ":" << where.line() << ": check failed\n";
    }
}
