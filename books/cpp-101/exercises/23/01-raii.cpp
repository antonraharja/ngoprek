// Chapter 23 example: a guard that always restores the state.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o raii exercises/23/01-raii.cpp
// Run:     ./raii

#include <iostream>
#include <string>
#include <utility>

class Section {
public:
    explicit Section(std::string title) : title_(std::move(title)) {
        std::cout << "<" << title_ << ">\n";
    }
    ~Section() { std::cout << "</" << title_ << ">\n"; }

    Section(const Section&) = delete;
    Section& operator=(const Section&) = delete;

private:
    std::string title_;
};

void report(int score) {
    Section section("report");
    if (score < 0) {
        std::cout << "no score\n";
        return;
    }
    std::cout << "score " << score << "\n";
}

int main() {
    report(10);
    report(-1);
    return 0;
}
