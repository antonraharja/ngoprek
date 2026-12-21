// Chapter 20 example: the same name in two namespaces.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o namespaces exercises/20/01-namespaces.cpp
// Run:     ./namespaces

#include <iostream>

namespace metric {

double speed_limit() {
    return 100;  // km/h
}

}  // namespace metric

namespace imperial {

double speed_limit() {
    return 62;  // mph
}

}  // namespace imperial

namespace game::physics {

double gravity() {
    return 9.81;
}

}  // namespace game::physics

int main() {
    std::cout << metric::speed_limit() << " km/h\n";
    std::cout << imperial::speed_limit() << " mph\n";

    using game::physics::gravity;
    std::cout << gravity() << " m/s2\n";
    return 0;
}
