// Chapter 26 example: a class template.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stack exercises/26/04-stack.cpp
// Run:     ./stack

#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Stack {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The stack must not be empty.
    T pop() {
        T top = std::move(values_.back());
        values_.pop_back();
        return top;
    }

    bool empty() const { return values_.empty(); }

private:
    std::vector<T> values_;
};

int main() {
    Stack<std::string> plates;
    plates.push("red");
    plates.push("blue");
    while (!plates.empty()) {
        std::cout << plates.pop() << "\n";
    }

    Stack<int> numbers;
    numbers.push(5);
    std::cout << numbers.pop() + 1 << "\n";
    return 0;
}
