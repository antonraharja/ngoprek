// Homework 29, challenge -- solution: Test first.
#include "check.h"
#include "roman.h"

#include <stdexcept>

// True if to_roman refuses the number.
bool refuses(int number) {
    try {
        to_roman(number);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
    check(to_roman(1) == "I");  // the simplest symbol
    check(to_roman(4) == "IV");  // subtraction
    check(to_roman(9) == "IX");
    check(to_roman(14) == "XIV");  // X, then a subtraction pair
    check(to_roman(40) == "XL");  // tens
    check(to_roman(90) == "XC");
    check(to_roman(400) == "CD");  // hundreds
    check(to_roman(1994) == "MCMXCIV");  // almost every rule
    check(to_roman(2026) == "MMXXVI");  // a normal year
    check(to_roman(3999) == "MMMCMXCIX");  // the largest
    check(refuses(0));  // wrong input
    check(refuses(-5));
    check(refuses(4000));
    return failures == 0 ? 0 : 1;
}
