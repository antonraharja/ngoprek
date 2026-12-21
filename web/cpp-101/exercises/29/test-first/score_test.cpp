// Chapter 29 example: tests written before the function.
#include "check.h"
#include "score.h"

#include <stdexcept>
#include <string_view>

// True if parse_score refuses the text.
bool refuses(std::string_view text) {
    try {
        parse_score(text);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
    check(parse_score("88") == 88);  // normal
    check(parse_score("0") == 0);    // edges
    check(parse_score("100") == 100);
    check(refuses("101"));           // wrong input
    check(refuses("-1"));
    check(refuses(""));
    check(refuses("8x"));
    return failures == 0 ? 0 : 1;
}
