// Chapter 22 example: std::shared_ptr counts its owners.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o shared exercises/22/03-shared.cpp
// Run:     ./shared

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    auto picture = std::make_shared<std::string>("tree.png");
    std::cout << "owners: " << picture.use_count() << "\n";
    {
        std::vector<std::shared_ptr<std::string>> sprites(3, picture);
        std::cout << "owners: " << picture.use_count() << "\n";
    }
    std::cout << "owners: " << picture.use_count() << "\n";
    return 0;
}
