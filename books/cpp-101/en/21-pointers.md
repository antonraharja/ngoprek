# 21. Pointers and lifetime

Every variable lives somewhere in memory. That place has an **address**,
a number. A **pointer** is a variable that holds an address. With
pointers, objects can refer to each other, as the rooms of a game do.

This chapter also asks a question that the earlier chapters could
ignore: how long does an object exist? A pointer is only useful while
the object it points at is still there. Most memory bugs in C++ come
from losing track of that.

## Address and value

Memory is a long row of numbered cells, one byte each. An `int` takes
four cells next to each other. The number of the first cell is the
address of the `int`. When you write `int score = 50;`, the compiler
picks a place for `score` and remembers it. You use the name, the
machine uses the address.

A pointer stores such an address in a variable of its own:

```cpp
int score = 50;
int* pointer = &score;

std::cout << std::boolalpha;
std::cout << "value: " << *pointer << "\n";
*pointer = 80;
std::cout << "score: " << score << "\n";

int other = 7;
pointer = &other;
std::cout << "value: " << *pointer << "\n";

pointer = nullptr;
std::cout << "points at something: " << (pointer != nullptr) << "\n";
```

    value: 50
    score: 80
    value: 7
    points at something: false

| Code | Read it as |
|---|---|
| `int* pointer` | a pointer to an `int` |
| `&score` | the address of `score` |
| `*pointer` | the value the pointer points at |
| `nullptr` | points at nothing |

Read the program line by line. `pointer = &score` stores where `score`
lives. `*pointer = 80` goes to that place and writes 80 there. There is
only one `int` with the value, so `score` is now 80. Then `pointer =
&other` makes the same pointer refer to a different variable. `score`
is not touched by that. Last, `nullptr` is a special value that means
"no address at all".

The symbols `*` and `&` each have two jobs. After a type, they make a
pointer or a reference. In front of a variable, `&` takes the address
and `*` goes to the value. Going to the value is called
**dereferencing** the pointer.

The address itself is a number you can print. `std::cout` shows it in
hexadecimal, with `0x` in front:

```cpp
int score = 50;
int* pointer = &score;

std::cout << "address of score:   " << &score << "\n";
std::cout << "value of pointer:   " << pointer << "\n";
std::cout << "address of pointer: " << &pointer << "\n";
std::cout << "size of an int:     " << sizeof(score) << " bytes\n";
std::cout << "size of a pointer:  " << sizeof(pointer) << " bytes\n";
```

    address of score:   0x7ffd1bc19a9c
    value of pointer:   0x7ffd1bc19a9c
    address of pointer: 0x7ffd1bc19aa0
    size of an int:     4 bytes
    size of a pointer:  8 bytes

The first two lines are the same: the pointer holds the address of
`score`. The pointer is a variable too, so it has an address of its own,
the third line. On a 64-bit system an address takes 8 bytes, whatever
type it points at.

::: try-this
Run `exercises/21/04-addresses.cpp` two or three times. The addresses
change. Linux puts the program at a different place on every start, so
that attackers cannot guess where things are. The distance between
`score` and `pointer` stays the same. Never store an address in a file
to use it in a later run.
:::

::: warn
Using `*pointer` while it is `nullptr` is undefined behaviour. In
practice, the program usually stops with `Segmentation fault`. Always
give a pointer a value when you create it, if only `nullptr`. A pointer
without a starting value, `int* pointer;`, holds an arbitrary address,
and nothing tells you that it is wrong.
:::

### Where the star goes

`int* pointer`, `int *pointer` and `int * pointer` mean the same thing.
This book writes `int* pointer`, because the type is "pointer to `int`".
There is one trap. The `*` belongs to each name separately:

```cpp
int* first, second;
first = &score;
second = &score;
```

    exercises/21/06-declare-error.cpp: In function ‘int main()’:
    exercises/21/06-declare-error.cpp:11:14: error: invalid conversion from ‘int*’ to ‘int’ [-fpermissive]
       11 |     second = &score;
          |              ^~~~~~
          |              |
          |              int*
    exercises/21/06-declare-error.cpp:11:14: note: possible fix: dereference with ‘*’
       11 |     second = &score;
          |              ^~~~~~
          |              *

Only `first` is a pointer. `second` is a plain `int`, so it cannot take
an address. The note `possible fix: dereference with ‘*’` is the
compiler's guess, and here it is the wrong one. The real fix is one
definition per line, which is the rule in this book anyway.

## Pointers as parameters

A function gets copies of its arguments. To let a function change a
variable of the caller, Chapter 13 used a reference. A pointer can do
the same job. Both versions of `swap` below exchange two numbers:

```cpp
void swap_with_pointers(int* a, int* b) {
    int old_a = *a;
    *a = *b;
    *b = old_a;
}

void swap_with_references(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;

    swap_with_pointers(&left, &right);
    std::cout << left << " " << right << "\n";

    swap_with_references(left, right);
```

    2 1
    1 2

The difference is at the call. With pointers the caller writes
`&left`, so the reader can see that `left` may change. Inside, the
function must write `*a` each time. With references the call looks like
any other call, and the body uses the names directly. A pointer
parameter can also be `nullptr`, so a careful function checks it first.
A reference cannot be empty, so there is nothing to check.

## Pointer or reference?

Both refer to another object. The differences:

| Reference | Pointer |
|---|---|
| always refers to something | may be `nullptr` |
| always refers to the same object | can be pointed elsewhere |
| used like the object itself | needs `*` or `->` |
| must be set when it is created | can be set later |

Use a reference when you can. Use a pointer when there may be nothing to
point at, or when it has to change.

A search that may fail is a typical case:

```cpp
Player* find_player(std::vector<Player>& players, const std::string& name) {
    for (Player& player : players) {
        if (player.name == name) {
            return &player;
        }
    }
    return nullptr;
}
```

```cpp
std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};

for (const std::string name : {"Arif", "Sari"}) {
    if (Player* player = find_player(players, name)) {
        player->score += 5;
        std::cout << player->name << " now has " << player->score << "\n";
    } else {
        std::cout << name << " is not playing\n";
    }
}
```

    Arif now has 100
    Sari is not playing

`player->score` is short for `(*player).score`. The brackets are needed
in the long form, because `.` binds more strongly than `*`. In a
condition, a pointer counts as `true` if it is not `nullptr`.

The `if` declares `player` in its condition. This is a shorter form of
Chapter 9's `if (auto at_sign = email.find('@'); at_sign != std::string::npos)`:
with no `;` and no separate test, the new variable itself is the
condition. As in Chapter 9, `player` exists only inside the `if` and its
`else`.

`find_player` returns the address of the element inside the vector, not
of a copy. That is why the loop uses `Player& player`. Changing
`player->score` in `main` changes the element in `players`.

A reference could not do this job. `find_player` would have to return
something even when there is no such player. The usual ways out are a
pointer that can be `nullptr`, as here, or a position, as Chapter 16's
`find` returns an iterator that can be `end()`.

### What happens without the check

Leave out the `if` and look for a player who is not there:

```cpp
int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};
    std::cout << "looking for Sari" << std::endl;
    Player* player = find_player(players, "Sari");
    std::cout << player->score << std::endl;  // no check for nullptr
    std::cout << "done" << std::endl;
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o null-crash exercises/21/08-null-crash.cpp
./null-crash
```

Output:

    looking for Sari
    Segmentation fault (core dumped)

No warning, and no line `done`. The operating system stopped the
program when it tried to read near address 0, which belongs to no one.
`Segmentation fault` tells you that memory was used wrongly, but not
where. Chapter 24 shows tools that name the line. The program uses
`std::endl`, which flushes the output at once. With `"\n"`, the first
line could still be waiting in a buffer when the program dies, and you
would see nothing at all.

### const and pointers

A pointer involves two things, the pointer and the value it points at.
Either can be `const`, and the position of `const` says which:

| Definition | May change the value? | May point elsewhere? |
|---|---|---|
| `int* p` | yes | yes |
| `const int* p` | no | yes |
| `int* const p` | yes | no |
| `const int* const p` | no | no |

Read it from right to left: `int* const p` is "p is a const pointer to
int". The compiler enforces both:

```cpp
const int* view = &score;  // may not change the value
view = &bonus;             // fine: it may point elsewhere
*view = 10;

int* const fixed = &score; // may not point elsewhere
*fixed = 10;               // fine: it may change the value
fixed = &bonus;
```

    exercises/21/07-const-error.cpp: In function ‘int main()’:
    exercises/21/07-const-error.cpp:13:11: error: assignment of read-only location ‘* view’
       13 |     *view = 10;
          |     ~~~~~~^~~~
    exercises/21/07-const-error.cpp:17:11: error: assignment of read-only variable ‘fixed’
       17 |     fixed = &bonus;
          |     ~~~~~~^~~~~~~~

`const int*` is the common one. It is the pointer version of `const
int&`: a function can look at the value but not change it. The
homework's `longest` returns such a pointer.

## Lifetime

Every object is created at one moment and destroyed at another. The time
in between is its **lifetime**. For a normal variable, it ends at the
closing brace of its block.

A class can react to that. A **destructor**, written `~Name()`, runs
when the object is destroyed:

```cpp
class Noisy {
public:
    explicit Noisy(std::string name) : name_(std::move(name)) {
        std::cout << "create " << name_ << "\n";
    }
    ~Noisy() { std::cout << "destroy " << name_ << "\n"; }

private:
    std::string name_;
};
```

```cpp
Noisy a("a");
{
    Noisy b("b");
    Noisy c("c");
    std::cout << "end of the inner block\n";
}
std::cout << "end of main\n";
```

    create a
    create b
    create c
    end of the inner block
    destroy c
    destroy b
    end of main
    destroy a

`b` and `c` end at the inner brace and `a` at the end of `main`. Objects
are destroyed in the opposite order of their creation. You never call
the destructor yourself, and you cannot forget it. Chapter 23 builds on
this.

Why the opposite order? A later object may depend on an earlier one.
`c` could hold a reference to `b`. If `b` went first, `c` would refer to
something that is gone, for the last moment of its life. Destroying in
reverse order means that whatever an object was built on is still there
when the object goes.

The same rule holds for every block, also for the body of a loop and of
a function:

```cpp
void visit() {
    Noisy guest("guest");
    std::cout << "in visit\n";
}

int main() {
    for (int round = 1; round <= 2; ++round) {
        Noisy step("step " + std::to_string(round));
        std::cout << "round " << round << "\n";
    }
    visit();
    visit();
    std::cout << "end of main\n";
```

    create step 1
    round 1
    destroy step 1
    create step 2
    round 2
    destroy step 2
    create guest
    in visit
    destroy guest
    create guest
    in visit
    destroy guest
    end of main

Each round of the loop creates a new `step` and destroys it at the end
of the round. Each call of `visit` creates a new `guest`. Nothing
survives from one round or one call to the next. That is also why a
local variable starts from its first value again on every call.

| Kind of object | Lifetime starts | Lifetime ends |
|---|---|---|
| local variable | at its definition | at the closing brace of its block |
| variable in a loop body, or the variable of a range-based `for` | each round | end of that round |
| variable declared in the brackets of `for (int i = 0; ...)` | before the first round | when the loop ends |
| function parameter | when the function is called | when the function returns |
| element of a vector | when it is added | when it is removed, or the vector ends |
| temporary, such as `std::string("a") + "b"` | where it is made | end of the full statement |

## Dangling pointers

A pointer does not keep an object alive. If the object is gone, the
pointer still holds the old address:

```cpp
int* pointer = nullptr;
{
    int number = 5;
    pointer = &number;
}
std::cout << *pointer;   // undefined behaviour: number is gone
```

That is a **dangling pointer**. The memory where `number` was is still
there. It is simply free for other uses now. The next function call may
put its own variables in the same place. So reading `*pointer` may give
5, or any other number, and writing through it may damage a variable
that has nothing to do with it. That is what **undefined behaviour**
means: the language makes no promise at all about what happens, and the
result can change with the compiler, the options, or the day.

Two common ways to get one:

- returning the address of a local variable
- keeping a pointer to an element of a vector, and then adding to the
  vector. When it runs out of room, it moves all its elements to a new
  place.

The first one the compiler often catches:

```cpp
int* make_number() {
    int number = 5;
    return &number;
}
```

    exercises/21/10-return-local.cpp: In function ‘int* make_number()’:
    exercises/21/10-return-local.cpp:11:12: warning: address of local variable ‘number’ returned [-Wreturn-local-addr]
       11 |     return &number;
          |            ^~~~~~~
    exercises/21/10-return-local.cpp:10:9: note: declared here
       10 |     int number = 5;
          |         ^~~~~~

g++ gives this warning even without `-Wall`. Treat it as an error. If
you run the program anyway, it prints `null`: g++ makes the function
return `nullptr` instead of the dead address. Another compiler may
return the old address. The compiler only sees simple cases like this
one. If the address passes through another
variable or another function first, there is no warning.

The second one needs a closer look at how a vector stores its elements.
They lie side by side in one piece of memory that the vector
requests while the program runs. Chapter 22 calls that memory the heap.
The vector asks for more room than it needs, its **capacity**. When
`push_back` finds the room full, the vector gets a larger piece, copies
or moves the elements over, and gives the old piece back. This program
watches the address of the first element, `numbers.data()`:

```cpp
std::vector<int> numbers;
const int* place = numbers.data();

for (int i = 1; i <= 20; ++i) {
    numbers.push_back(i);
    if (numbers.data() != place) {
        std::cout << "size " << numbers.size() << ", capacity "
                  << numbers.capacity() << ": moved to a new place\n";
        place = numbers.data();
    }
}
```

    size 1, capacity 1: moved to a new place
    size 2, capacity 2: moved to a new place
    size 3, capacity 4: moved to a new place
    size 5, capacity 8: moved to a new place
    size 9, capacity 16: moved to a new place
    size 17, capacity 32: moved to a new place

In 20 calls to `push_back`, the capacity changed six times, and the
elements moved five times: the first line is the first allocation,
with nothing to move yet. The capacity
doubles each time, so moves become rarer as the vector grows. With g++'s
library the numbers are 1, 2, 4, 8 and so on. Other libraries use other
steps. Any pointer, reference or iterator to an element is invalid after
such a move, and you cannot see from the outside when it will happen.

| Operation on a `std::vector` | Pointers to elements stay valid? |
|---|---|
| reading, changing an element's value | yes |
| `push_back`, `insert` within the capacity | yes, for elements before the change |
| `push_back`, `insert` beyond the capacity | no, none |
| `erase` | only for elements before the erased one |
| `clear`, or the vector ends | no, none |
| `reserve(n)` with a larger n | no, none |

Rule: whoever uses a pointer must be sure that the object lives long
enough. In practice that means three habits:

1. Keep pointers short-lived. Get the pointer, use it, and do not store
   it for later.
2. Do not change a vector while you hold pointers into it.
3. If an object must be found again later, remember its position or its
   name, not its address.

Chapter 24 shows tools that find mistakes of this kind.

::: try-this
In `exercises/21/11-grow.cpp`, add `numbers.reserve(20);` on a new line
between `const int* place = numbers.data();` and the `for` loop.
Predict the output, then run it. How many lines are left, and why
is there still one?
:::

::: note
Older code uses C arrays, `int scores[3];`, and walks through them with
pointer arithmetic, `*(scores + 1)`. You may meet that in other people's
code. In this book a `std::vector` or `std::array` does the job, and
indexes or ranges take the place of pointer arithmetic.
:::

## Homework

::: homework
### Problem 1 — Trace it

Read `exercises/21/homework/01-trace.cpp` and write down what it prints.
Make a drawing with boxes for the variables and arrows for the pointers.
Then run it.

### Problem 2 — Longest word

Open `exercises/21/homework/02-longest.cpp`. Return a pointer to the
longest word, or `nullptr` if there are no words.

### Problem 3 — Dangling

Open `exercises/21/homework/03-dangling.cpp`. It prints that the first
element has moved. Explain why, and change the program so that `first`
is valid when it is used.

### Challenge — Timer

Open `exercises/21/homework/04-timer.cpp`. It measures how long a loop
takes. Write a class `Timer` that stores the time in its constructor and
prints the time passed in its destructor. Then `main` only needs
`Timer timer("sum");` at the start. The member that stores the time has
the type that `now()` returns, `std::chrono::steady_clock::time_point`.
:::

Stuck or finished? Open the
[homework solutions page](21-pointers-solutions.html).
