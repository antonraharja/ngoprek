// Chapter 17 example: designated initialisers in the wrong order.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o designated-order exercises/17/06-designated-order.cpp
// Run:     ./designated-order

#include <string>

struct Book {
    std::string title;
    int pages = 0;
    bool finished = false;
};

int main() {
    Book book{.pages = 612, .title = "Dune"};
    return book.pages;
}
