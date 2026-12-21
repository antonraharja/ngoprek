// Chapter 27 example: an exception class of your own, with extra
// information.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o own-exception exercises/27/10-own-exception.cpp
// Run:     ./own-exception

#include <format>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class LineError : public std::runtime_error {
public:
    LineError(int line, const std::string& message)
        : std::runtime_error(std::format("line {}: {}", line, message)), line_(line) {}
    int line() const { return line_; }

private:
    int line_;
};

void check_lines(const std::vector<std::string>& lines) {
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        if (lines[i].empty()) {
            throw LineError(i + 1, "empty line");
        }
    }
}

int main() {
    try {
        check_lines({"Keiko 88", "Arif 79", "", "Sari 91"});
    } catch (const LineError& error) {
        std::cout << error.what() << "\n";
        std::cout << "go to line " << error.line() << " and fix it\n";
    }

    try {
        check_lines({""});
    } catch (const std::exception& error) {
        std::cout << "as a std::exception: " << error.what() << "\n";
    }
    return 0;
}
