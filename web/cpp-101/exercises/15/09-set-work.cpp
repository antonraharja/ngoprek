// Chapter 15 example: a set from a vector: sorted, no duplicates,
// quick to ask.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o set-work exercises/15/09-set-work.cpp
// Run:     ./set-work

#include <iostream>
#include <set>
#include <vector>

int main() {
    std::vector<int> rolls = {4, 2, 6, 2, 4, 4, 1};
    std::set<int> faces(rolls.begin(), rolls.end());

    for (int face : faces) {
        std::cout << face << " ";
    }
    std::cout << "\n";

    std::cout << std::boolalpha;
    std::cout << "rolled a 6: " << faces.contains(6) << "\n";
    std::cout << "rolled a 3: " << faces.contains(3) << "\n";
    faces.erase(6);
    std::cout << faces.size() << " different faces left\n";
    return 0;
}
