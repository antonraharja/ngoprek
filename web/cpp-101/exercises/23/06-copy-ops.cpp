// Chapter 23 example: copy constructor or copy assignment.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy-ops exercises/23/06-copy-ops.cpp
// Run:     ./copy-ops

#include <iostream>
#include <string>
#include <utility>

class Note {
public:
    explicit Note(std::string text) : text_(std::move(text)) {}

    Note(const Note& other) : text_(other.text_) {
        std::cout << "copy constructor: " << text_ << "\n";
    }

    Note& operator=(const Note& other) {
        std::cout << "copy assignment: " << text_ << " becomes " << other.text_ << "\n";
        text_ = other.text_;
        return *this;
    }

private:
    std::string text_;
};

int main() {
    Note a("buy rice");
    Note b = a;       // a new object: constructor
    Note c("call Arif");
    c = a;            // c exists already: assignment
    return 0;
}
