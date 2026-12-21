// Part 3 mini-project: Number Guess (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/finished.cpp
// Run:     ./number-guess

#include <format>
#include <iostream>
#include <limits>
#include <random>
#include <string>

int main() {
    constexpr int lowest = 1;
    constexpr int highest = 100;
    constexpr int max_guesses = 7;

    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> pick(lowest, highest);

    bool again = true;
    while (again) {
        int secret = pick(generator);
        bool found = false;
        int used = 0;

        std::cout << std::format("I picked a number from {} to {}. You have {} guesses.\n",
                                 lowest, highest, max_guesses);

        while (!found && used < max_guesses) {
            std::cout << std::format("Guess {}: ", used + 1);
            int guess = 0;
            if (!(std::cin >> guess)) {
                if (std::cin.eof()) {
                    std::cout << "\nNo more input.\n";
                    return 1;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "That is not a number.\n";
                continue;
            }
            if (guess < lowest || guess > highest) {
                std::cout << "That is out of range.\n";
                continue;
            }

            ++used;
            if (guess == secret) {
                found = true;
            } else if (guess < secret) {
                std::cout << "Too low.\n";
            } else {
                std::cout << "Too high.\n";
            }
        }

        if (found) {
            std::cout << std::format("Correct, in {} guesses.\n", used);
        } else {
            std::cout << std::format("Out of guesses. It was {}.\n", secret);
        }

        std::cout << "Again? (y/n): ";
        std::string answer;
        if (!(std::cin >> answer)) {
            std::cout << "\nNo more input.\n";
            return 1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        again = answer[0] == 'y' || answer[0] == 'Y';
    }
    return 0;
}
