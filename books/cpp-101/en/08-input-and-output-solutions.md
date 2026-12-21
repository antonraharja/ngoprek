# 08. Input and formatted output — Homework solutions

The solution files are in `exercises/08/homework/solutions/`.

## Problem 1 — Rectangle

**How to think about it.** Input, work, output. The sizes may have
decimals, so both are `double`.

```cpp
double width = 0;
double height = 0;

std::cout << "Width: ";
std::cin >> width;
std::cout << "Height: ";
std::cin >> height;

std::cout << "Area: " << width * height << "\n";
std::cout << "Perimeter: " << 2 * (width + height) << "\n";
```

**Common mistakes.**

- Using `int`. Typing `4.5` then stores 4 and leaves `.5` behind, which
  breaks the next read.
- `2 * width + height` without parentheses.

## Problem 2 — Skipped question

**How to think about it.** The newline after the age is still waiting,
and `getline` takes it as an empty line. Skip it with `std::ws`:

```cpp
std::getline(std::cin >> std::ws, city);
```

    Age: 16
    City: Banda Aceh
    16, from Banda Aceh

**Common mistakes.**

- Replacing `getline` with `std::cin >> city`. It waits, but reads only
  `Banda`.

## Problem 3 — Receipt

**How to think about it.** Two columns: 12 wide to the left, 10 wide to
the right with two decimals. The line of dashes is an empty string
filled up with `-` to 22, the total width.

```cpp
double noodles = 2 * 12.5;
double tea = 8.5;

std::cout << std::format("{:<12}{:>10.2f}\n", "Noodles x2", noodles);
std::cout << std::format("{:<12}{:>10.2f}\n", "Iced tea x1", tea);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10.2f}\n", "Total", noodles + tea);
```

**Common mistakes.**

- `{:10.2}` without the `f`. That means two *significant* digits, so 25
  is fine but 33.5 becomes 34.

## Challenge — Temperature

**How to think about it.** Work out both results first, then print three
lines with the same pattern.

```cpp
double celsius = 0;
std::cout << "Celsius: ";
std::cin >> celsius;

double fahrenheit = celsius * 9 / 5 + 32;
double kelvin = celsius + 273.15;

std::cout << std::format("{:<12}{:>8.1f}\n", "Celsius", celsius);
std::cout << std::format("{:<12}{:>8.1f}\n", "Fahrenheit", fahrenheit);
std::cout << std::format("{:<12}{:>8.1f}\n", "Kelvin", kelvin);
```

**Common mistakes.**

- `celsius * (9 / 5) + 32`. The part in parentheses is a whole-number
  division and gives 1. `celsius * 9 / 5` is safe, because `celsius * 9`
  is already a `double`.
