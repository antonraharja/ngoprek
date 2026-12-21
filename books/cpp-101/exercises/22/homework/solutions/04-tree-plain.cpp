// Homework 22, problem 4 -- solution: Search tree, a wrong attempt:
// insert with a plain pointer. This file does not compile, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tree-plain exercises/22/homework/solutions/04-tree-plain.cpp
// Run:     (does not compile)

#include <iostream>
#include <memory>

struct Node {
    int value = 0;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

void insert(Node* node, int value) {
    if (node == nullptr) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left.get(), value);
    } else {
        insert(node->right.get(), value);
    }
}

int main() {
    std::unique_ptr<Node> root;
    for (int value : {50, 30, 70}) {
        insert(root.get(), value);
    }
    std::cout << std::boolalpha << (root == nullptr) << "\n";
    return 0;
}
