// Chapter 12 example: the same problem with a loop and with
// recursion.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sum-digits exercises/12/13-sum-digits.cpp
// Run:     ./sum-digits

#include <iostream>

int sum_digits_loop(int number) {
    int sum = 0;
    while (number > 0) {
        sum += number % 10;
        number /= 10;
    }
    return sum;
}

int sum_digits(int number) {
    if (number < 10) {
        return number;
    }
    return number % 10 + sum_digits(number / 10);
}

int main() {
    std::cout << sum_digits_loop(4096) << " " << sum_digits(4096) << "\n";
    return 0;
}
