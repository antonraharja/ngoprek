// Homework 23, problem 3: Rule of zero.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rule-of-zero exercises/23/homework/03-rule-of-zero.cpp
// Run:     ./rule-of-zero

#include <algorithm>
#include <cstddef>
#include <iostream>

// This class manages its memory by hand and is wrong when copied.
// TODO: rewrite it with std::vector.
class Scores {
public:
    explicit Scores(std::size_t count) : data_(new int[count]{}), count_(count) {}
    ~Scores() { delete[] data_; }
    Scores(const Scores&) = delete;             // TODO: make copies work
    Scores& operator=(const Scores&) = delete;

    void set(std::size_t index, int value) { data_[index] = value; }
    // data_ + count_ is pointer arithmetic: the address just past the last
    // element. std::max_element searches from data_ up to there.
    int best() const { return *std::max_element(data_, data_ + count_); }

private:
    int* data_;
    std::size_t count_;
};

int main() {
    Scores today(3);
    today.set(1, 42);
    std::cout << today.best() << "\n";
    return 0;
}
