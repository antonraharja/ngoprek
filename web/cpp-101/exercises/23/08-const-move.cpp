// Chapter 23 example: std::move of a const object copies it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-move exercises/23/08-const-move.cpp
// Run:     ./const-move

#include <iostream>
#include <utility>
#include <vector>

struct Big {
    Big() = default;
    Big(const Big&) { std::cout << "copy\n"; }
    Big(Big&&) noexcept { std::cout << "move\n"; }  // noexcept: cannot fail
};

int main() {
    Big normal;
    const Big fixed;

    std::vector<Big> box;
    box.reserve(2);  // room for two, so the vector does not grow in between
    box.push_back(std::move(normal));
    box.push_back(std::move(fixed));  // const cannot be moved from
    return 0;
}
