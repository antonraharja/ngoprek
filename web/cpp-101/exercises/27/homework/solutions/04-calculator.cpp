// Homework 27, problem 4 -- solution: Calculator for whole lines.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o calculator exercises/27/homework/solutions/04-calculator.cpp
// Run:     ./calculator

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

double read_number(std::istream& in) {
    double number = 0;
    if (!(in >> number)) {
        throw std::runtime_error("a number is missing");
    }
    return number;
}

double calculate(const std::string& line) {
    std::istringstream in(line);
    double result = read_number(in);
    char operation = ' ';
    while (in >> operation) {
        double number = read_number(in);
        switch (operation) {
        case '+':
            result += number;
            break;
        case '-':
            result -= number;
            break;
        case '*':
            result *= number;
            break;
        case '/':
            if (number == 0) {
                throw std::runtime_error("division by zero");
            }
            result /= number;
            break;
        default:
            throw std::runtime_error(std::string("unknown operation ") + operation);
        }
    }
    return result;
}

int main() {
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        try {
            std::cout << calculate(line) << "\n";
        } catch (const std::runtime_error& error) {
            std::cout << "error: " << error.what() << "\n";
        }
    }
    std::cout << "\n";
    return 0;
}
