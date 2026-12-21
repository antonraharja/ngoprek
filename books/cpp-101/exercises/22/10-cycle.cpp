// Chapter 22 example: two shared_ptrs that own each other are never
// destroyed.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cycle exercises/22/10-cycle.cpp
// Run:     ./cycle

#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Person {
    std::string name;
    std::shared_ptr<Person> best_friend;

    explicit Person(std::string person_name) : name(std::move(person_name)) {}
    ~Person() { std::cout << "goodbye " << name << "\n"; }
};

int main() {
    {
        auto keiko = std::make_shared<Person>("Keiko");
        auto arif = std::make_shared<Person>("Arif");
        keiko->best_friend = arif;
        std::cout << "Arif has " << arif.use_count() << " owners\n";
    }
    std::cout << "after the first block\n";
    {
        auto sari = std::make_shared<Person>("Sari");
        auto budi = std::make_shared<Person>("Budi");
        sari->best_friend = budi;
        budi->best_friend = sari;  // now they own each other
        std::cout << "Sari has " << sari.use_count() << " owners\n";
    }
    std::cout << "after the second block\n";
    return 0;
}
