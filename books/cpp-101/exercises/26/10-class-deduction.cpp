// Chapter 26 example: the compiler can find the type of a class
// template from the constructor.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o class-deduction exercises/26/10-class-deduction.cpp
// Run:     ./class-deduction

#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Box {
public:
    explicit Box(T value) : value_(value) {}
    const T& get() const { return value_; }

private:
    T value_;
};

int main() {
    std::vector numbers{3, 1, 4};        // std::vector<int>
    Box number(42);                      // Box<int>
    Box name(std::string("Keiko"));      // Box<std::string>
    Box text("Arif");                    // Box<const char*>, not a string

    std::cout << numbers.size() << " " << number.get() << " " << name.get().size() << "\n";
    std::cout << text.get() << "\n";
    return 0;
}
