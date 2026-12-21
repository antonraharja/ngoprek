// Chapter 17 example: the semicolon after a struct. This file does
// not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-semicolon exercises/17/05-missing-semicolon.cpp
// Run:     ./missing-semicolon

struct Book {
    int pages = 0;
}

int main() {
    Book book;
    return book.pages;
}
