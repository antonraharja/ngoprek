// Chapter 18 example: touching a private member. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o private-error exercises/18/02-private-error.cpp
// Run:     (does not compile)

class Counter {
public:
    void add() { ++value_; }

private:
    int value_ = 0;
};

int main() {
    Counter counter;
    counter.add();
    counter.value_ = 1000;
    return 0;
}
