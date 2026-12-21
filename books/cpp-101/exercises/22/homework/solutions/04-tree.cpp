// Homework 22, problem 4 -- solution: Search tree.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tree exercises/22/homework/solutions/04-tree.cpp
// Run:     ./tree

#include <iostream>
#include <memory>

struct Node {
    int value = 0;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

void insert(std::unique_ptr<Node>& node, int value) {
    if (!node) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left, value);
    } else {
        insert(node->right, value);
    }
}

void print_sorted(const Node* node) {
    if (node == nullptr) {
        return;
    }
    print_sorted(node->left.get());
    std::cout << node->value << " ";
    print_sorted(node->right.get());
}

int main() {
    std::unique_ptr<Node> root;
    for (int value : {50, 30, 70, 20, 40, 60}) {
        insert(root, value);
    }
    print_sorted(root.get());
    std::cout << "\n";
    return 0;
}
