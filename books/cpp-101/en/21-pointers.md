# 21. Pointers and lifetime

Every variable lives somewhere in memory. That place has an **address**,
a number. A **pointer** is a variable that holds an address. With
pointers, objects can refer to each other, as the rooms of a game do.

## Address and value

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

The symbols `*` and `&` each have two jobs. After a type, they make a
pointer or a reference. In front of a variable, `&` takes the address
and `*` goes to the value.

::: warn
Using `*pointer` while it is `nullptr` is undefined behaviour. In
practice, the program usually stops with `Segmentation fault`. Always
give a pointer a value when you create it, if only `nullptr`.
:::

## Pointer or reference?

Both refer to another object. The differences:

| Reference | Pointer |
|---|---|
| always refers to something | may be `nullptr` |
| always refers to the same object | can be pointed elsewhere |
| used like the object itself | needs `*` or `->` |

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
if (Player* player = find_player(players, name)) {
    player->score += 5;
    std::cout << player->name << " now has " << player->score << "\n";
} else {
    std::cout << name << " is not playing\n";
}
```

    Arif now has 100
    Sari is not playing

`player->score` is short for `(*player).score`. In a condition, a
pointer counts as `true` if it is not `nullptr`.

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

That is a **dangling pointer**. Two common ways to get one:

- returning the address of a local variable
- keeping a pointer to an element of a vector, and then adding to the
  vector. When it runs out of room, it moves all its elements to a new
  place.

Rule: whoever uses a pointer must be sure that the object lives long
enough. Chapter 24 shows tools that find mistakes of this kind.

::: try-this
In `exercises/21/01-pointer.cpp`, print `pointer` itself, without the
`*`, before it becomes `nullptr`. That is the address. Run the program
twice and compare.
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
`Timer timer("sum");` at the start.
:::

Stuck or finished? Open the
[homework solutions page](21-pointers-solutions.html).
