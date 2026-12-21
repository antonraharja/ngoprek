// Chapter 17 example: a struct with an enum member.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tasks exercises/17/12-tasks.cpp
// Run:     ./tasks

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

enum class Priority { low, medium, high };

struct Task {
    std::string title;
    Priority priority = Priority::medium;
    bool done = false;
};

std::string to_string(Priority priority) {
    switch (priority) {
    case Priority::low:
        return "low";
    case Priority::medium:
        return "medium";
    case Priority::high:
        return "high";
    }
    return "unknown";
}

int main() {
    std::vector<Task> tasks = {
        {"Water the plants", Priority::low},
        {"Finish homework", Priority::high},
        {"Buy bread"},
        {"Fix bike", Priority::high, true},
    };

    std::ranges::stable_sort(tasks, std::ranges::greater(), &Task::priority);
    for (const Task& task : tasks) {
        std::cout << (task.done ? "[x] " : "[ ] ") << task.title << " (" << to_string(task.priority)
                  << ")\n";
    }

    auto open = std::ranges::count(tasks, false, &Task::done);
    std::cout << open << " tasks open\n";
    return 0;
}
