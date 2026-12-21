// Chapter 15 example: std::pair holds two values; a structured
// binding takes it apart.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o pair exercises/15/08-pair.cpp
// Run:     ./pair

#include <iostream>
#include <string>
#include <utility>

std::pair<int, int> min_and_max(int a, int b, int c) {
    int low = a;
    int high = a;
    for (int n : {b, c}) {
        if (n < low) {
            low = n;
        }
        if (n > high) {
            high = n;
        }
    }
    return {low, high};
}

int main() {
    std::pair<std::string, int> entry = {"Keiko", 88};
    std::cout << entry.first << " scored " << entry.second << "\n";

    auto [low, high] = min_and_max(7, 2, 9);
    std::cout << "low " << low << ", high " << high << "\n";
    return 0;
}
