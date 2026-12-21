// Homework 26, problem 3 -- solution: Queue.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o queue exercises/26/homework/solutions/03-queue.cpp
// Run:     ./queue

#include <deque>
#include <iostream>
#include <string>
#include <utility>

template <typename T>
class Queue {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The queue must not be empty.
    T pop() {
        T front = std::move(values_.front());
        values_.pop_front();
        return front;
    }

    std::size_t size() const { return values_.size(); }
    bool empty() const { return values_.empty(); }

private:
    std::deque<T> values_;
};

int main() {
    Queue<std::string> line;
    line.push("Keiko");
    line.push("Arif");
    std::cout << line.size() << " waiting\n";
    while (!line.empty()) {
        std::cout << line.pop() << "\n";
    }
    return 0;
}
