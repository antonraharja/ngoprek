#pragma once

#include <string>

// Turns a number from 1 to 3999 into a Roman number: 4 is "IV", 2026 is
// "MMXXVI". Throws std::invalid_argument for 0, negative numbers and
// numbers above 3999, which have no Roman number in everyday use.
std::string to_roman(int number);
