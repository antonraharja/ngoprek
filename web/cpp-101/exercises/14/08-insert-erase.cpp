// Chapter 14 example: adding and removing in the middle of a vector.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o insert-erase exercises/14/08-insert-erase.cpp
// Run:     ./insert-erase

#include <iostream>
#include <string>
#include <vector>

void print(const std::vector<std::string>& queue) {
    for (const std::string& name : queue) {
        std::cout << name << " ";
    }
    std::cout << "\n";
}

int main() {
    std::vector<std::string> queue = {"Keiko", "Arif", "Budi"};
    queue.insert(queue.begin(), "Sari");
    print(queue);
    queue.insert(queue.begin() + 2, "Dewi");
    print(queue);
    queue.erase(queue.begin() + 1);
    print(queue);
    std::erase(queue, "Budi");
    print(queue);
    return 0;
}
