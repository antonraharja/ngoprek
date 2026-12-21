# 24. Finding bugs

Undefined behaviour is dangerous because nothing seems wrong. This
chapter introduces the tools that make such bugs visible.

## A bug that hides

`exercises/24/01-use-after-free.cpp` keeps a reference to an element
while the vector grows, the problem from Chapter 21:

```cpp
std::vector<int> numbers = {1, 2, 3};
int& first = numbers[0];
numbers.push_back(4);
std::cout << first << "\n";
```

It compiles without a warning. It may print 1, the right answer, or some
other number. That depends on what the old piece of memory contains by
then. It can work for weeks and fail on the day of the demonstration.

## Sanitizers

g++ can build checks into the program. Add these options:

    -g -fsanitize=address,undefined

- **AddressSanitizer** watches every access to memory: outside the
  bounds, after the end of the lifetime, and leaks.
- **UndefinedBehaviorSanitizer** finds overflow and other rule
  violations.
- `-g` adds line numbers to the messages.

```
$ g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o moved exercises/24/01-use-after-free.cpp
$ ./moved 2>&1 | head -5
=================================================================
==4711==ERROR: AddressSanitizer: heap-use-after-free on address 0x759041be0010 at pc 0x5
READ of size 4 at 0x759041be0010 thread T0
    #0 0x5581c0de in main exercises/24/01-use-after-free.cpp:13
    #1 0x5581c0de in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
```

The report is long. Read it like a compiler error, from the top:

1. The kind of error: `heap-use-after-free`, an access to heap memory
   that was already given back.
2. `READ of size 4`: it read one `int`.
3. The lines that start with `#0`, `#1`: where it happened. Look for the
   first one with **your** file. Here it is the line that prints
   `first`.

Further down, the report also says where the memory was released: inside
`push_back`.

Programs with sanitizers run slower. Use them for all your development,
and leave them out of the version you give to others.

## More examples

`exercises/24/02-overflow.cpp` multiplies 1 to 13:

    $ g++ -std=c++20 -g -fsanitize=address,undefined -o overflow exercises/24/02-overflow.cpp
    $ ./overflow
    exercises/24/02-overflow.cpp:11:17: runtime error: signed integer overflow: 479001600 * 13 cannot be represented in type 'int'
    1932053504

Without the sanitizer you would only see the last line, and perhaps
believe it.

`exercises/24/03-out-of-bounds.cpp` adds up three scores, but its loop
uses `<=` and reads a fourth. What you see depends on the compiler:

- **g++ 15 and later** check `[]` in the library when you compile
  without optimisation. The program stops with
  `Assertion '__n < this->size()' failed`. The message names a library
  file, not your line.
- **g++ 13 and 14** do not check, so the program prints something. With
  the sanitizers it stops with `heap-buffer-overflow`.

Do not rely on the first. Professional programs are compiled with
optimisation, and then that check is not there.

## Looking inside with gdb

Sanitizers find broken rules. They do not find wrong logic.
`exercises/24/04-debug-me.cpp` should print the highest temperature of
-5, -2 and -9. It prints 0.

A **debugger** runs the program step by step and shows the variables.
Compile with `-g` and start gdb:

    Reading symbols from ./debug-me...
    (gdb) break highest
    Breakpoint 1 at 0x1299: file exercises/24/04-debug-me.cpp, line 9.
    (gdb) run
    Starting program: /home/budi/cpp-work/debug-me
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

    Breakpoint 1, highest (values=std::vector of length 3, capacity 3 = {...})
        at exercises/24/04-debug-me.cpp:9
    9	int highest(const std::vector<int>& values) {
    (gdb) next
    10	    int best = 0;
    (gdb) print best
    $1 = 1431655638
    (gdb) next
    11	    for (int value : values) {
    (gdb) next
    12	        if (value > best) {
    (gdb) print value
    $2 = -5
    (gdb) print best
    $3 = 0
    (gdb) quit
    A debugging session is active.

    	Inferior 1 [process 36195] will be killed.

    Quit anyway? (y or n) y

gdb shows the line that will run **next**. At the first `print best`, the
line `int best = 0;` had not run yet, so `best` held an arbitrary
number. Later it is 0. The first value, -5, is not above 0, and neither
are the others. That is the bug: the starting value should be the first
element, as Chapter 11 said.

| Command | Short | Does |
|---|---|---|
| `break name` | `b` | stop when the function starts, or `break 12` for a line |
| `run` | `r` | start the program |
| `next` | `n` | run one line |
| `step` | `s` | the same, but go into functions |
| `print x` | `p` | show a value |
| `backtrace` | `bt` | which function called which |
| `continue` | `c` | run on to the next stop |
| `quit` | `q` | leave |

When a program crashes, run it in gdb and type `bt`. You see the line of
the crash at once. VS Code can do the same with its own buttons, through
the C/C++ extension.

## assert

An **assertion** states what must be true at this point:

```cpp
double average(const std::vector<int>& values) {
    assert(!values.empty());
    double sum = 0;
    for (int value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}
```

    5
    assert: exercises/24/05-assert.cpp:11: double average(const std::vector<int>&): Assertion `!values.empty()' failed.
    Aborted (core dumped)

If it is false, the program stops and names the file and line. Use
`assert`, from `<cassert>`, for mistakes of the programmer. For mistakes
of the user, such as wrong input, give a message instead.

## A method

1. **Repeat it.** Find an input that always shows the bug.
2. **Make it small.** Remove everything that is not needed.
3. **Look, do not guess.** Use a sanitizer, the debugger, or print the
   values.
4. **Explain it** before you change anything.
5. **Fix it, then test the same input again.**

::: try-this
Fix `exercises/24/04-debug-me.cpp`, and run it in gdb again to see
`best` change.
:::

## Homework

::: homework
### Problem 1 — Grid

`exercises/24/homework/01-grid.cpp` should print three rows of dots.
Compile it with the sanitizers, find the line, and fix it. If the
message does not name your file, run the program in gdb and type `bt`.

### Problem 2 — Remove the even numbers

`exercises/24/homework/02-remove-even.cpp` should print `1 3 5`. No
sanitizer complains. Trace it, or use gdb, and fix it.

### Problem 3 — Leak

`exercises/24/homework/03-leak.cpp` prints the right number and still
has a bug. Let AddressSanitizer show it, then fix it without writing
`delete`.

### Challenge — Binary search

`exercises/24/homework/04-binary-search.cpp` looks for a number in a
sorted vector by halving the range. It finds 5 and 1, then hangs at 4.
Stop it with Ctrl + C. Find out why and repair it. It has more than one mistake.
:::

Stuck or finished? Open the
[homework solutions page](24-finding-bugs-solutions.html).
