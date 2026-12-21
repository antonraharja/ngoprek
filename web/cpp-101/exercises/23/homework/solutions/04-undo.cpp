// Homework 23, problem 4 -- solution: Undo.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o undo exercises/23/homework/solutions/04-undo.cpp
// Run:     ./undo

#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Editor {
public:
    void type(const std::string& text) {
        history_.push_back(text_);
        text_ += text;
    }

    bool undo() {
        if (history_.empty()) {
            return false;
        }
        text_ = std::move(history_.back());
        history_.pop_back();
        return true;
    }

    const std::string& text() const { return text_; }

private:
    std::string text_;
    std::vector<std::string> history_;
};

int main() {
    Editor editor;
    editor.type("Hello");
    editor.type(", world");
    editor.type("!!!");
    std::cout << editor.text() << "\n";
    while (editor.undo()) {
        std::cout << "[" << editor.text() << "]\n";
    }
    return 0;
}
