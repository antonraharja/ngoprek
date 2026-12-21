// Homework 22, problem 4: Search tree.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tree exercises/22/homework/04-tree.cpp
// Run:     ./tree

#include <iostream>
#include <memory>

struct Node {
    int value = 0;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

// TODO: insert and print_sorted, both recursive.

int main() {
    std::unique_ptr<Node> root;
    // TODO: insert 50, 30, 70, 20, 40, 60 and print them in order.
    std::cout << std::boolalpha << (root == nullptr) << "\n";
    return 0;
}
