// Chapter 22 example: a linked list made of unique_ptrs.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o list exercises/22/02-list.cpp
// Run:     ./list

#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Node {
    std::string text;
    std::unique_ptr<Node> next;
};

int main() {
    std::unique_ptr<Node> head;
    for (const std::string text : {"third", "second", "first"}) {
        auto node = std::make_unique<Node>(text);
        node->next = std::move(head);
        head = std::move(node);
    }

    for (const Node* node = head.get(); node != nullptr; node = node->next.get()) {
        std::cout << node->text << "\n";
    }
    return 0;
}
