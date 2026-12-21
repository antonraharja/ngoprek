# 04. Reading compiler errors — Homework solutions

The solution files are in `exercises/04/homework/solutions/`.

## Problem 1 — Fix one

The first messages are:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^

The string starts with `"` and the line ends before another `"` appears.
Add it before the semicolon:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    return 0;
}
```

The other messages were side effects and disappear with the first.

## Problem 2 — Fix three

**How to think about it.** Fix the first error only, then compile again.

1. The line printing `Level 1` has no `;` at its end.
2. `std:cout` has one colon. It needs two.
3. The closing `}` of `main` is missing at the end of the file.

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    std::cout << "Level 2\n";
    std::cout << "Level 3\n";
    return 0;
}
```

**Common mistakes.**

- Looking for the missing `}` on the line g++ names. It names the end of
  the file, where it stopped looking.

## Problem 3 — Wrong output

It prints:

    Apples: 4
    Pears: 5
    Total: 45

`<< 4 << 5` prints 4, then 5 right next to it. Nothing was added. Use
`+`:

```cpp
std::cout << "Total: " << 4 + 5 << "\n";
```

The compiler gave no warning because printing two numbers is perfectly
legal. Only a person can see that this is not what was wanted.

## Challenge — Break it

- **Without `int`:** C++ requires a type in front of every function
  name. For `main`, g++ only warns:
  `ISO C++ forbids declaration of 'main' with no type`.
- **Without the first `{`:** g++ expects the body of `main` and reports
  an error at the next line, not at the line where you removed it.
- **`Main`:** the file compiles, but the last step, **linking**, fails
  with `undefined reference to 'main'`. C++ treats uppercase and
  lowercase as different, so there is now no `main`. Linker messages
  have no line number, which is how you recognise them.
- **Without `std::`:** `'cout' was not declared in this scope`, with a
  suggestion to write `std::cout`.

You can now recognise these four when they happen by accident.
