// Homework 23, problem 3 -- solution: Rule of zero.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rule-of-zero exercises/23/homework/solutions/03-rule-of-zero.cpp
// Run:     ./rule-of-zero

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

class Scores {
public:
    explicit Scores(std::size_t count) : data_(count) {}

    void set(std::size_t index, int value) { data_.at(index) = value; }
    int best() const { return std::ranges::max(data_); }

private:
    std::vector<int> data_;
};

int main() {
    Scores today(3);
    today.set(1, 42);

    Scores copy = today;
    copy.set(2, 99);
    std::cout << today.best() << " " << copy.best() << "\n";
    return 0;
}
