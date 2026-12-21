// Chapter 15 example: reading a missing key with [] adds it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-key exercises/15/04-missing-key.cpp
// Run:     ./missing-key

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> stock = {{"rice", 12}, {"tea", 4}};
    std::cout << "size " << stock.size() << "\n";

    std::cout << "coffee: " << stock["coffee"] << "\n";
    std::cout << "size " << stock.size() << "\n";

    for (const auto& [item, count] : stock) {
        std::cout << item << " " << count << "\n";
    }
    return 0;
}
