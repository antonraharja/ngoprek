# 13. References and const

This chapter answers one question: when you pass a variable to a
function, does the function get the variable or a copy of it?

The answer decides two things. Can the function change your variable?
And does the computer have to copy the value first, which for a long
text or a list of a million numbers takes time and memory? C++ lets you
choose, for each parameter, and the choice is written in the type.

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

Chapter 12 showed that each call gets its own variables. For
`heal_copy`, that means a new `int` called `health` is created, and the
50 is copied into it. There are now two variables with the value 50,
one in `main` and one in `heal_copy`. Adding 20 changes the second one.
When the function returns, the second one is destroyed, and the 70 is
lost.

For `heal`, no new `int` is created. The name `health` inside the
function refers to the variable of `main` itself. There is only one
variable, and it ends up with 70.

Copying by default is the safe choice. When you call a function, you
can be sure it does not change your variables, unless its parameter
type says `&`. You can see that from the declaration alone, without
reading the body.

The classic example is a swap. With copies, the function swaps its own
two variables and nothing else:

```cpp
void swap_copies(int a, int b) {
    int old_a = a;
    a = b;
    b = old_a;
}

void swap_values(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;
    swap_copies(left, right);
    std::cout << "after swap_copies: " << left << " " << right << "\n";
    swap_values(left, right);
    std::cout << "after swap_values: " << left << " " << right << "\n";
```

    after swap_copies: 1 2
    after swap_values: 2 1

The two functions have exactly the same body. Only the parameter types
differ, and with them the result. The standard library has this
function ready as `std::swap`, in `<utility>`.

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

Picture memory as a row of boxes. `score` is one box. `copy` is a second
box, which received a copy of what was in the first. `same` is not a
box at all. It is a second label stuck on the box of `score`. Whatever
you do through either label happens to the same box.

"It stays connected" has a consequence that surprises many people. An
`=` with a reference on the left does not move the label. It copies a
value into the box:

```cpp
int keiko = 10;
int arif = 20;
int& player = keiko;

player = arif;
player += 1;

std::cout << "keiko " << keiko << ", arif " << arif << "\n";
```

    keiko 21, arif 20

`player = arif;` does not make `player` a name for `arif`. It stores 20
in the variable that `player` names, which is `keiko`. Then `+= 1`
makes it 21. `arif` is never touched. There is no way to connect a
reference to another variable later, and that is why it must be
connected when it is created: `int& player;` on its own does not
compile.

A reference must also be connected to a variable, something with a
place in memory. Try to pass a plain number to `heal`:

```cpp
void heal(int& health) {
    health += 20;
}

int main() {
    heal(50);
    return 0;
}
```

    exercises/13/06-no-variable.cpp: In function ‘int main()’:
    exercises/13/06-no-variable.cpp:12:10: error: cannot bind non-const lvalue reference of type ‘int&’ to an rvalue of type ‘int’
       12 |     heal(50);
          |          ^~
    exercises/13/06-no-variable.cpp:7:16: note: initializing argument 1 of ‘void heal(int&)’
        7 | void heal(int& health) {
          |           ~~~~~^~~~~~

The words are technical, but the meaning is simple. An **lvalue** is
something with a place in memory, such as a variable. It can stand on
the left of an `=`. An **rvalue** is a value without a place, such as
the number 50 or the result of `a + b`. `heal` wants a place to write
the new health into, and `50` has none. The `note` points to the
parameter that caused the problem.

## const references

Copying an `int` costs almost nothing. Copying a text of a million
characters does not. A reference avoids the copy, but it would also allow the function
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

int main() {
    std::string story = "the cat sat on the mat";
    std::cout << count_letter(story, 't') << "\n";
    std::cout << count_letter("tattoo", 't') << "\n";
    return 0;
}
```

`const std::string&` means: do not copy, and promise not to change. The
compiler holds you to the promise. It also accepts text typed directly
into the call, such as `count_letter("tattoo", 't')`, which a plain `&`
does not.

    5
    3

For `count_letter("tattoo", 't')`, there is no `std::string` variable
to connect to. The compiler creates a temporary string from the quoted
text, connects `text` to it, and destroys it after the call. That is
allowed for a `const` reference, because the function cannot write into
the temporary. For a plain `&` it is refused, as with `heal(50)`,
because a change to a temporary would be lost without anyone noticing.

The promise is checked. A function that takes a `const` reference and
tries to change it does not compile:

```cpp
#include <string>

void shout(const std::string& text) {
    text += "!";
}

int main() {
    std::string word = "goal";
    shout(word);
    return 0;
}
```

The first lines of the message (shortened):

    exercises/13/07-const-promise.cpp: In function ‘void shout(const std::string&)’:
    exercises/13/07-const-promise.cpp:10:10: error: no match for ‘operator+=’ (operand types are ‘const std::string’ {aka ‘const std::__cxx11::basic_string<char>’} and ‘const char [2]’)
       10 |     text += "!";
          |     ~~~~~^~~~~~
    exercises/13/07-const-promise.cpp:10:10: note: there are 5 candidates

The message is long, because `std::string` has a long real name. Look
for the important words: the operand types are `const std::string` and
`const char [2]`. The second is the quoted text `"!"`: two characters,
the `!` and the invisible end marker of Chapter 7. There is no `+=` for
a `const` string, because `+=` changes it. The lines that follow the
first error list the `+=` functions that do exist and explain why each
one does not fit. You can usually stop reading after the first two
lines.

This is the most useful kind of compiler error. The mistake is found
when you build the program, not by a user weeks later, and the message
points to the exact line.

## Which one to use

| Parameter | Use it for |
|---|---|
| `int x` | small values: `int`, `double`, `bool`, `char` |
| `const std::string& x` | reading strings; later also vectors (Chapter 14) and your own types (Chapter 17) |
| `std::string& x` | changing the caller's variable |

Why not pass everything as a `const` reference? For small values, a
copy is as cheap as a reference, or cheaper. A reference is passed as
the address of the variable, and every use inside the function has to
follow that address. An `int` is no larger than an address. Copying it
is the simplest thing the computer can do.

For a `std::string`, a copy means asking for new memory and copying
every character. For a text of a few letters that is fast, but it is
never free, and in a loop it adds up. The `const&` costs the same no
matter how long the text is.

Prefer returning a result over changing a parameter. `score =
with_bonus(score, 50);` shows the change in the calling line.
`add_bonus(score, 50);` hides it.

```cpp
int with_bonus(int score, int bonus) {
    return score + bonus;
}

void add_bonus(int& score, int bonus) {
    score += bonus;
}

int main() {
    int a = 100;
    a = with_bonus(a, 50);
    int b = 100;
    add_bonus(b, 50);
    int c = with_bonus(100, 50);
    std::cout << a << " " << b << " " << c << "\n";
```

    150 150 150

All three give 150, but they read differently. `a = with_bonus(a, 50);`
says in the calling line that `a` changes. `add_bonus(b, 50);` looks
the same as a call that only reads `b`; you have to know the function
to know that `b` changes. And only `with_bonus` can be used with a plain
number, as for `c`, or in the middle of a calculation.

Use a non-`const` reference when changing the caller's variable is the
whole point of the function, as in `swap`, or in `order` from Problem 3
of the homework, or when the object is large and you change only a small
part of it.

## std::string_view

`std::string_view` is made for reading text. It is a small value that
says "this text, from here to there", whoever owns it:

```cpp
bool is_command(std::string_view text) {
    return text.starts_with('/');
}

int main() {
    std::string typed = "/help me";
    std::cout << std::boolalpha;
    std::cout << is_command(typed) << "\n";
    std::cout << is_command("hello") << "\n";
    return 0;
}
```

    true
    false

It works with a `std::string` and with quoted text, never copies the
characters, and is passed without `&`. It has `size`, `find`, `substr`
and most other reading functions of `std::string`.

Inside, a `std::string_view` is only two numbers: where the text starts
in memory, and how many characters it has. Copying a view copies those
two numbers, not the text. That is why it is passed by value, like an
`int`.

`substr` on a view returns another view of a part of the same text. No
characters are copied:

```cpp
std::string_view first_word(std::string_view text) {
    auto space = text.find(' ');
    if (space == std::string_view::npos) {
        return text;
    }
    return text.substr(0, space);
}

int main() {
    std::string line = "copy this text";
    std::string_view word = first_word(line);
    std::cout << "[" << word << "] has " << word.size() << " characters\n";
    std::cout << "[" << first_word("single") << "]\n";

    std::string owned{word};
    owned += "!";
    std::cout << owned << " " << line << "\n";
```

    [copy] has 4 characters
    [single]
    copy! copy this text

`first_word` returns a view of the first four characters of `line`. When
you need a string of your own, to keep or to change, create one from
the view: `std::string owned{word};`. Then `owned` has its own copy of
the characters, and adding the `!` does not affect `line`.

`find` on a view returns `std::string_view::npos` when it finds
nothing, the same idea as `std::string::npos` in Chapter 7.

A `std::string_view` does not own the text. Use it for parameters. Do
not keep one after the string it looks at is gone. The end of the next section shows what
happens then.

| You want to | Use |
|---|---|
| read a text in a function | `std::string_view` or `const std::string&` |
| change the caller's text | `std::string&` |
| keep a text for later | `std::string` |
| return a new text | `std::string` |

## A reference that outlives its variable

Never return a reference to a variable that belongs to the function:

```cpp
const std::string& broken() {
    std::string text = "hello";
    return text;
}
```

    exercises/13/09-dangling.cpp: In function ‘const std::string& broken()’:
    exercises/13/09-dangling.cpp:12:12: warning: reference to local variable ‘text’ returned [-Wreturn-local-addr]
       12 |     return text;
          |            ^~~~
    exercises/13/09-dangling.cpp:11:17: note: declared here
       11 |     std::string text = "hello";
          |                 ^~~~

`text` is destroyed when the function ends, so the reference points to
nothing. This is a **dangling reference**, and using it is undefined
behaviour. This program asks for the size of the string through the
dangling reference:

```bash
./dangling
```

Output:

    Segmentation fault (core dumped)

Here it crashed. It could just as well have printed a wrong number, or
5 by luck, and then failed on another day. Undefined behaviour means
that the rules of C++ no longer say what the program does. That is why
the compiler warns. Treat the warning as an error.

The fix is to return by value: `std::string fine() { ... }`. The
compiler is good at avoiding the copy there. It builds the string
directly in the place where the caller wants it.

Returning a reference is fine when the variable lives longer than the
call. A function that receives a reference and returns that same
reference is safe when the caller passed a variable, because that
variable still exists. A `const&` parameter also accepts a temporary
value, such as `"hello"` or the result of another function. That value
is destroyed at the end of the line, so the returned reference must not
be kept. A function that returns a reference to its own local variable
is never safe.

The same problem exists for `std::string_view`, and here the compiler
does not warn. A view of a string that has been destroyed is a
**dangling view**. `make_name` returns a new string. Nothing keeps that
string, so it is destroyed at the end of the line, and `name` is left
looking at memory that no longer holds the text:

```cpp
std::string make_name() {
    return "Keiko Tanaka, class 10A";
}

int main() {
    std::string_view name = make_name();
    std::cout << "[" << name << "]\n";

    std::string kept = make_name();
    std::string_view safe = kept;
    std::cout << "[" << safe << "]\n";
    return 0;
}
```

`exercises/13/12-dangling-view.cpp` is this program. On the machine used
for this book, the first line printed random characters followed by
`ass 10A]`, and the random part changed on every run. The second line is
correct, `[Keiko Tanaka, class 10A]`, because `kept` still exists while
`safe` is used. The rule: the string must be stored in a variable that
lives at least as long as the view.

A view of quoted text, such as `first_word("single")`, is safe, because
quoted text exists for the whole run of the program.

::: try-this
Remove the `&` from `heal` in `exercises/13/01-copy-or-reference.cpp`
and run it. Then put it back and call `heal(50)`. Read the error: there
is no variable to connect to.
:::

::: try-this
In `exercises/13/11-two-names.cpp`, add `arif += 5;` at the end and print
both again. Does `player` follow? Then change `int& player = keiko;` to
`int player = keiko;` and predict the output before you run it.
:::

## Homework

::: homework
### Problem 1 — Add a bonus

Open `exercises/13/homework/01-add-bonus.cpp`. It should print 150 but
prints 100. Fix it with one character.

### Problem 2 — The right parameter

Open `exercises/13/homework/02-right-parameter.cpp`. It works. Decide
for each function whether its parameter type is the best choice, and
change those that are not. If a new parameter type needs it, you may
also change the body of the function. The output must stay the same.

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
