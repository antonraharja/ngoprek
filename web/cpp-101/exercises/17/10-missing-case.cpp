// Chapter 17 example: a switch that forgets a value. This file
// compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-case exercises/17/10-missing-case.cpp
// Run:     ./missing-case

#include <iostream>
#include <string>

enum class Light { red, yellow, green, flashing };

std::string to_string(Light light) {
    switch (light) {
    case Light::red:
        return "red";
    case Light::yellow:
        return "yellow";
    case Light::green:
        return "green";
    }
    return "unknown";
}

int main() {
    std::cout << to_string(Light::flashing) << "\n";
    return 0;
}
