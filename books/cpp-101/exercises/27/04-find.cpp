// Chapter 27 example: an optional that holds a struct.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o find exercises/27/04-find.cpp
// Run:     ./find

#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Student {
    std::string name;
    int score = 0;
};

std::optional<Student> find(const std::vector<Student>& students, const std::string& name) {
    for (const Student& student : students) {
        if (student.name == name) {
            return student;
        }
    }
    return std::nullopt;
}

int main() {
    const std::vector<Student> students = {{"Keiko", 88}, {"Arif", 79}};

    std::optional<Student> found = find(students, "Arif");
    if (found.has_value()) {
        std::cout << found->name << " has " << found->score << "\n";
    }

    std::optional<Student> missing = find(students, "Budi");
    std::cout << std::boolalpha << missing.has_value() << "\n";
    std::cout << find(students, "Budi").value_or(Student{"nobody", 0}).name << "\n";
    return 0;
}
