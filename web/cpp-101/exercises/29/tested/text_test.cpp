// Chapter 29 example: tests for split.
#include "check.h"
#include "text.h"

#include <string>
#include <vector>

using Parts = std::vector<std::string>;

int main() {
    check(split("a,b,c", ',') == Parts{"a", "b", "c"});
    check(split("one", ',') == Parts{"one"});
    check(split("a,,b", ',') == Parts{"a", "", "b"});
    check(split("", ',') == Parts{""});
    check(split("a,", ',') == Parts{"a", ""});
    return failures == 0 ? 0 : 1;
}
