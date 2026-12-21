// Chapter 17 example: grouping values that belong together.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o struct exercises/17/01-struct.cpp
// Run:     ./struct

#include <format>
#include <iostream>
#include <string>
#include <vector>

struct Book {
    std::string title;
    int pages = 0;
    bool finished = false;
};

void print(const Book& book) {
    std::cout << std::format("{} ({} pages){}\n", book.title, book.pages,
                             book.finished ? ", finished" : "");
}

int main() {
    Book first{"Laskar Pelangi", 529, true};
    Book second{.title = "Dune", .pages = 612};

    second.pages = 688;
    second.finished = true;

    std::vector<Book> shelf = {first, second, {"Emma", 474}};
    for (const Book& book : shelf) {
        print(book);
    }
    return 0;
}
