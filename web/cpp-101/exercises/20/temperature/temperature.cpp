// Definitions: what the functions do.
#include "temperature.h"

namespace temperature {

double to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}

double to_celsius(double fahrenheit) {
    return (fahrenheit - 32) * 5 / 9;
}

}  // namespace temperature
