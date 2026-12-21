// Chapter 14 example: the ways to create a vector, and the braces
// trap.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o create exercises/14/06-create.cpp
// Run:     ./create

#include <iostream>
#include <string>
#include <vector>

void print(const std::string& label, const std::vector<int>& numbers) {
    std::cout << label << " (" << numbers.size() << "):";
    for (int number : numbers) {
        std::cout << " " << number;
    }
    std::cout << "\n";
}

int main() {
    std::vector<int> empty;
    std::vector<int> listed = {4, 8, 15};
    std::vector<int> zeros(4);
    std::vector<int> sevens(3, 7);
    std::vector<int> braces{3, 7};

    print("empty", empty);
    print("listed", listed);
    print("zeros", zeros);
    print("sevens", sevens);
    print("braces", braces);
    return 0;
}
