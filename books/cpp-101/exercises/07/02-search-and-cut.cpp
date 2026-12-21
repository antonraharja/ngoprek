// Chapter 07 example: find, substr and replace.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o search-and-cut exercises/07/02-search-and-cut.cpp
// Run:     ./search-and-cut

#include <iostream>
#include <string>

int main() {
    std::string email = "budi@example.com";

    auto at = email.find('@');
    std::string user = email.substr(0, at);
    std::string host = email.substr(at + 1);
    std::cout << "user: " << user << "\n";
    std::cout << "host: " << host << "\n";

    std::cout << std::boolalpha;
    std::cout << "ends with .com: " << email.ends_with(".com") << "\n";
    std::cout << "has a space: " << (email.find(' ') != std::string::npos) << "\n";

    email.replace(0, at, "arif");
    std::cout << email << "\n";
    return 0;
}
