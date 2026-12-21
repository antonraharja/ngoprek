// Chapter 21 example: lifetime in a loop and in a function.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o loop-lifetime exercises/21/09-loop-lifetime.cpp
// Run:     ./loop-lifetime

#include <iostream>
#include <string>
#include <utility>

class Noisy {
public:
    explicit Noisy(std::string name) : name_(std::move(name)) {
        std::cout << "create " << name_ << "\n";
    }
    ~Noisy() { std::cout << "destroy " << name_ << "\n"; }

private:
    std::string name_;
};

void visit() {
    Noisy guest("guest");
    std::cout << "in visit\n";
}

int main() {
    for (int round = 1; round <= 2; ++round) {
        Noisy step("step " + std::to_string(round));
        std::cout << "round " << round << "\n";
    }
    visit();
    visit();
    std::cout << "end of main\n";
    return 0;
}
