// Homework 17, problem 3 -- solution: Contacts.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o contacts exercises/17/homework/solutions/03-contacts.cpp
// Run:     ./contacts

#include <algorithm>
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

    for (const Contact& contact : contacts) {
        if (contact.city == "Bandung") {
            std::cout << contact.name << "\n";
        }
    }

    const Contact& oldest = std::ranges::max(contacts, {}, &Contact::age);
    std::cout << "oldest: " << oldest.name << "\n";
    return 0;
}
