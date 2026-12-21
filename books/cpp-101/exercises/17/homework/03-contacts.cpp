// Homework 17, problem 3: Contacts.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o contacts exercises/17/homework/03-contacts.cpp
// Run:     ./contacts

#include <iostream>
#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string city;
    int age = 0;
};

int main() {
    std::vector<Contact> contacts = {
        {"Keiko", "Bandung", 16}, {"Arif", "Medan", 19}, {"Sari", "Bandung", 18}};
    // TODO: print everyone from Bandung, then the oldest contact.
    std::cout << contacts.size() << " contacts\n";
    return 0;
}
