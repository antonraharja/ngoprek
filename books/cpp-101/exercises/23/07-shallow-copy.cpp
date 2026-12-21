// Chapter 23 example: a class with a plain pointer, copied by the
// compiler. Undefined behaviour, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o shallow-copy exercises/23/07-shallow-copy.cpp
// Run:     ./shallow-copy

#include <cstddef>
#include <iostream>

// Manages memory by hand and lets the compiler write the copy. Wrong.
class Scores {
public:
    explicit Scores(std::size_t count) : data_(new int[count]{}), count_(count) {}
    ~Scores() { delete[] data_; }

    void set(std::size_t index, int value) { data_[index] = value; }
    int get(std::size_t index) const { return data_[index]; }

private:
    int* data_;
    std::size_t count_;
};

int main() {
    Scores today(3);
    Scores copy = today;  // copies the pointer, not the numbers
    copy.set(0, 99);
    std::cout << "today[0] is " << today.get(0) << std::endl;
    return 0;
}  // both destructors delete the same memory
