// Chapter 17 example: a type with a fixed list of values.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o enum-class exercises/17/02-enum-class.cpp
// Run:     ./enum-class

#include <iostream>
#include <string>

enum class Light { red, yellow, green };

Light next(Light light) {
    switch (light) {
    case Light::red:
        return Light::green;
    case Light::green:
        return Light::yellow;
    case Light::yellow:
        return Light::red;
    }
    return Light::red;
}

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
    Light light = Light::red;
    for (int i = 0; i < 4; ++i) {
        std::cout << to_string(light) << "\n";
        light = next(light);
    }
    return 0;
}
