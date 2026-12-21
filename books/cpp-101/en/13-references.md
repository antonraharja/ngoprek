# 13. References and const

This chapter answers one question: when you pass a variable to a
function, does the function get the variable or a copy of it?

## A copy by default

```cpp
void heal_copy(int health) {
    health += 20;
}

void heal(int& health) {
    health += 20;
}

int main() {
    int health = 50;
    heal_copy(health);
    std::cout << "after heal_copy: " << health << "\n";
    heal(health);
    std::cout << "after heal: " << health << "\n";
```

    after heal_copy: 50
    after heal: 70

`heal_copy` receives a **copy**. It changes the copy, which disappears
when the function ends. The variable in `main` is untouched.

`heal` has an `&` after the type. Its parameter is a **reference**:
another name for the caller's variable. What the function does to it
happens to the original.

## What a reference is

```cpp
int score = 10;
int& same = score;
int copy = score;

same += 5;
copy += 100;

std::cout << "score " << score << ", same " << same << ", copy " << copy << "\n";
```

    score 15, same 15, copy 110

`same` and `score` are two names for one place in memory. `copy` has its
own place. A reference must be connected when it is created, and it
stays connected to the same variable.

## const references

Copying an `int` costs nothing. Copying a text of a million characters
does. A reference avoids the copy, but it would also allow the function
to change the original. `const` removes that permission:

```cpp
int count_letter(const std::string& text, char wanted) {
    int count = 0;
    for (char letter : text) {
        if (letter == wanted) {
            ++count;
        }
    }
    return count;
}
```

`const std::string&` means: do not copy, and promise not to change. The
compiler holds you to the promise. It also accepts text typed directly
into the call, such as `count_letter("tattoo", 't')`, which a plain `&`
does not.

## Which one to use

| Parameter | Use it for |
|---|---|
| `int x` | small values: `int`, `double`, `bool`, `char` |
| `const std::string& x` | reading strings, vectors and your own types |
| `std::string& x` | changing the caller's variable |

Prefer returning a result over changing a parameter. `score =
add_bonus(score, 50);` shows the change in the calling line.
`add_bonus(score, 50);` hides it.

## std::string_view

`std::string_view` is made for reading text. It is a small value that
says "this text, from here to there", whoever owns it:

```cpp
bool is_command(std::string_view text) {
    return text.starts_with('/');
}
```

It works with a `std::string` and with quoted text, never copies the
characters, and is passed without `&`. It has `size`, `find`, `substr`
and most other reading functions of `std::string`.

It does not own the text. Use it for parameters. Do not keep one after
the string it looks at is gone.

## A reference that outlives its variable

Never return a reference to a variable that belongs to the function:

```cpp
const std::string& broken() {
    std::string text = "hello";
    return text;   // warning: reference to local variable 'text' returned
}
```

`text` is destroyed when the function ends, so the reference points to
nothing. This is a **dangling reference**, and using it is undefined
behaviour. Return by value: `std::string fine() { ... }`. The compiler
is good at avoiding the copy there.

::: try-this
Remove the `&` from `heal` in `exercises/13/01-copy-or-reference.cpp`
and run it. Then put it back and call `heal(50)`. Read the error: there
is no variable to connect to.
:::

## Homework

::: homework
### Problem 1 — Add a bonus

Open `exercises/13/homework/01-add-bonus.cpp`. It should print 150 but
prints 100. Fix it with one character.

### Problem 2 — The right parameter

Open `exercises/13/homework/02-right-parameter.cpp`. It works. Decide
for each function whether its parameter type is the best choice, and
change those that are not. The output must stay the same.

### Problem 3 — Put in order

Open `exercises/13/homework/03-order.cpp`. Write `order(a, b)`, which
swaps the caller's two variables when the first is larger.

### Challenge — Trim

Open `exercises/13/homework/04-trim.cpp`. Return a text without the
spaces at both ends. `std::string_view` has `remove_prefix(n)` and
`remove_suffix(n)`, which make the view smaller without touching the
text.
:::

Stuck or finished? Open the
[homework solutions page](13-references-solutions.html).
