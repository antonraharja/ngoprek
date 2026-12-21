#include "text.h"

std::string repeat(const std::string& text, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) {
        result += text;
    }
    return result;
}

std::string framed(const std::string& text) {
    std::string line = "+" + repeat("-", static_cast<int>(text.size()) + 2) + "+\n";
    return line + "| " + text + " |\n" + line;
}
