#include "roman.h"

#include <stdexcept>
#include <string_view>
#include <vector>

struct Symbol {
    int value;
    std::string_view text;
};

std::string to_roman(int number) {
    if (number < 1 || number > 3999) {
        throw std::invalid_argument("no Roman number for " + std::to_string(number));
    }
    // From large to small, with the subtraction pairs (900, 400, ...).
    const std::vector<Symbol> symbols = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"}, {100, "C"},
        {90, "XC"},  {50, "L"},   {40, "XL"}, {10, "X"},   {9, "IX"},
        {5, "V"},    {4, "IV"},   {1, "I"},
    };
    std::string result;
    for (const Symbol& symbol : symbols) {
        while (number >= symbol.value) {
            result += symbol.text;
            number -= symbol.value;
        }
    }
    return result;
}
