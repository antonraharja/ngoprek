// Chapter 21 example: objects say when they are created and
// destroyed.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o lifetime exercises/21/03-lifetime.cpp
// Run:     ./lifetime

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

int main() {
    Noisy a("a");
    {
        Noisy b("b");
        Noisy c("c");
        std::cout << "end of the inner block\n";
    }
    std::cout << "end of main\n";
    return 0;
}
