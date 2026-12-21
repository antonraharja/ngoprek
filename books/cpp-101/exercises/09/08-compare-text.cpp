// Chapter 09 example: comparing strings and characters.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o compare-text exercises/09/08-compare-text.cpp
// Run:     ./compare-text

#include <iostream>
#include <string>

int main() {
    std::string fruit = "apple";

    std::cout << std::boolalpha;
    std::cout << "apple < banana:  " << (fruit < "banana") << "\n";
    std::cout << "apple < apricot: " << (fruit < "apricot") << "\n";
    std::cout << "apple < Banana:  " << (fruit < "Banana") << "\n";
    std::cout << "app < apple:     " << (std::string("app") < fruit) << "\n";
    std::cout << "10 < 9 as text:  " << (std::string("10") < "9") << "\n";
    std::cout << "'B' < 'a':       " << ('B' < 'a') << "\n";
    std::cout << "apple == Apple:  " << (fruit == "Apple") << "\n";
    return 0;
}
