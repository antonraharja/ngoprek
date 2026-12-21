// Homework 16, problem 3: Replace the loops.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o replace-loops exercises/16/homework/03-replace-loops.cpp
// Run:     ./replace-loops

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> ages = {15, 12, 18, 21, 9};

    int adults = 0;
    for (int age : ages) {
        if (age >= 18) {
            ++adults;
        }
    }

    int youngest = ages[0];
    for (int age : ages) {
        if (age < youngest) {
            youngest = age;
        }
    }

    int sum = 0;
    for (int age : ages) {
        sum += age;
    }

    std::cout << adults << " " << youngest << " " << sum << "\n";
    return 0;
}
