// Chapter 13 example: reading a text through a std::string_view
// without copying it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o view-functions exercises/13/10-view-functions.cpp
// Run:     ./view-functions

#include <iostream>
#include <string>
#include <string_view>

std::string_view first_word(std::string_view text) {
    auto space = text.find(' ');
    if (space == std::string_view::npos) {
        return text;
    }
    return text.substr(0, space);
}

int main() {
    std::string line = "copy this text";
    std::string_view word = first_word(line);
    std::cout << "[" << word << "] has " << word.size() << " characters\n";
    std::cout << "[" << first_word("single") << "]\n";

    std::string owned{word};
    owned += "!";
    std::cout << owned << " " << line << "\n";
    return 0;
}
