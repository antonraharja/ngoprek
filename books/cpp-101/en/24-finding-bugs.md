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

### Why C++ does not check

Other languages check every access to a list and stop with a clear
message. C++ does not, by design. A check costs a comparison on every
access, and C++ is used where that matters: games, browsers, operating
systems. So the language says: if a program reads outside a vector,
uses a dangling pointer, or lets an `int` overflow, the result is
**undefined**. The compiler may assume that it never happens, and it
generates code that is fast for correct programs and does anything at
all for wrong ones.

"Anything at all" includes the right answer. That is the worst case,
because the bug stays hidden. It may appear only with other input, on
another computer, or after a change in a different part of the
program.

| Kind of bug | Compiler warns? | Visible when running? |
|---|---|---|
| syntax or type error | always, it stops | |
| some dangling pointers, some unused values | with `-Wall -Wextra` | |
| reading past the end, use after free | rarely | sometimes, by luck |
| overflow of an `int` | rarely | wrong numbers, maybe |
| wrong logic | no | wrong output |

The tools in this chapter fill the empty places in that table.

## Let the compiler help first

The cheapest tool is the one you already use: `-Wall -Wextra`. g++
knows some patterns of undefined behaviour and warns about them. The
dangling pointer from Chapter 21, written out:

```cpp
int* pointer = nullptr;
{
    int number = 5;
    pointer = &number;
}
std::cout << *pointer << "\n";  // number is gone
```

    exercises/24/06-dangling-scope.cpp: In function ‘int main()’:
    exercises/24/06-dangling-scope.cpp:15:30: warning: using dangling pointer ‘pointer’ to ‘number’ [-Wdangling-pointer=]
       15 |     std::cout << *pointer << "\n";  // number is gone
          |                              ^~~~
    exercises/24/06-dangling-scope.cpp:12:13: note: ‘number’ declared here
       12 |         int number = 5;
          |             ^~~~~~

`-Wdangling-pointer` is part of `-Wall`. It only sees simple cases,
where everything happens inside one function. If the pointer passes
through another function, or the object lives in a vector, as in
`exercises/24/01-use-after-free.cpp`, the compiler stays silent. A
warning is a gift. Fix every one before you look for anything else.

## Sanitizers

g++ can build checks into the program. Add these options:

    -g -fsanitize=address,undefined

- **AddressSanitizer** watches every access to memory: outside the
  bounds, after the end of the lifetime, and leaks.
- **UndefinedBehaviorSanitizer** finds overflow and other rule
  violations.
- `-g` adds line numbers to the messages.

The sanitizer writes its report to the **standard error**, a second
output next to the normal one that `std::cout` writes to. Both appear in
the terminal, but `|` passes on only the normal output. `2>&1` sends the
standard error (output number 2) into the normal output (number 1), so
that `head -5` can cut the report to its first five lines:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o use-after-free exercises/24/01-use-after-free.cpp
./use-after-free 2>&1 | head -5
```

Output:

    =================================================================
    ==4711==ERROR: AddressSanitizer: heap-use-after-free on address 0x779e541e0010 at pc 0x5f2922c847d0 bp 0x7fffd7b908c0 sp 0x7fffd7b908b0
    READ of size 4 at 0x779e541e0010 thread T0
        #0 0x5f2922c847cf in main exercises/24/01-use-after-free.cpp:13
        #1 0x7b7e54e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59

The report is long. Read it like a compiler error, from the top:

1. The kind of error: `heap-use-after-free`, an access to heap memory
   that was already given back.
2. `READ of size 4`: it read one `int`.
3. The lines that start with `#0`, `#1`: where it happened. Look for the
   first one with **your** file. Here it is the line that prints
   `first`.

Further down, the report also says where the memory was released: inside
`push_back`. It has three lists of functions, and each list has one
line in your file. `grep` prints only the lines that match a pattern.
With `-E`, a `|` inside the pattern means "or", and `^` means "at the
start of the line". So this pattern keeps the lines that start with
`freed` or `previously`, and the lines that contain `in main `:

```bash
./use-after-free 2>&1 | grep -E "^freed|^previously|in main "
```

Output:

        #0 0x5ccd3120e7cf in main exercises/24/01-use-after-free.cpp:13
    freed by thread T0 here:
        #9 0x5ccd3120e67d in main exercises/24/01-use-after-free.cpp:12
    previously allocated by thread T0 here:
        #7 0x5ccd3120e5ac in main exercises/24/01-use-after-free.cpp:10

That is the whole story of the bug in three lines. Line 10 created the
vector and its memory. Line 12, the `push_back`, gave that memory back
when it moved the elements. Line 13 read from it afterwards. Numbers
such as `#9` count the library functions in between, which you can
skip.

### How it works

AddressSanitizer keeps a second, smaller map of memory, the **shadow**
memory, with one entry for every 8 bytes. Each entry says whether those
bytes may be used right now. `-fsanitize=address` makes the compiler
add a look at the shadow before every read and write. Released memory
is marked as forbidden and kept out of use for a while, so a late access
lands on a forbidden place and is reported. Around every object it
leaves a small forbidden gap, so a read one past the end is caught too.

That bookkeeping costs. Programs with sanitizers run slower, often
about twice as slow, and use more memory. Use them for all your
development, and leave them out of the version you give to others.

The sanitizer also catches the dangling pointer from the previous
section, at run time, without relying on a warning:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o dangling-scope exercises/24/06-dangling-scope.cpp
./dangling-scope 2>&1 | grep -E "ERROR|'number'"
```

Output:

    ==4711==ERROR: AddressSanitizer: stack-use-after-scope on address 0x75c99cef0020 at pc 0x5b42fc6484ec bp 0x7fff9f93cc40 sp 0x7fff9f93cc30
        [32, 36) 'number' (line 12) <== Memory access at offset 32 is inside this variable

`stack-use-after-scope` is the stack version of the problem: a local
variable whose block has ended. The second line names the variable and
the line where it was defined.

## More examples

`exercises/24/02-overflow.cpp` multiplies 1 to 13:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o overflow exercises/24/02-overflow.cpp
./overflow
```

Output:

    exercises/24/02-overflow.cpp:11:17: runtime error: signed integer overflow: 479001600 * 13 cannot be represented in type 'int'
    1932053504

Without the sanitizer you would only see the last line, and perhaps
believe it.

13! is 6,227,020,800. An `int` holds at most 2,147,483,647, so the
result does not fit. The machine keeps only the lowest 32 bits of the
product, which happen to make 1932053504. For signed types such as
`int`, overflow is undefined behaviour. The fix is a larger type:
`long long` holds up to about 9.2 × 10^18, enough for 20!.

`exercises/24/03-out-of-bounds.cpp` adds up three scores, 10, 20 and
30, but its loop uses `<=` and reads a fourth. What you see depends on
the compiler:

- **g++ 15 and later** check `[]` in the library when you compile
  without optimisation. The program stops with
  `Assertion '__n < this->size()' failed`. The message names a library
  file, not your line. This also happens with the sanitizers: the
  library check stops the program before AddressSanitizer sees the
  read.
- **g++ 13 and 14** do not check, so the program prints something. With
  the sanitizers it stops with `heap-buffer-overflow`.

Do not rely on the first. Professional programs are compiled with
optimisation, and then that check is not there. With `-O2`, the
optimisation level used for releases, the program prints a sum:

```bash
g++ -std=c++20 -O2 -o fast exercises/24/03-out-of-bounds.cpp
./fast
```

Output:

    60

The output looks right, and the program is still wrong. It read memory
after the third score, which is not part of the vector, and added
whatever it found there. Another program, another compiler or another
run may find something else.

You can switch the library check on yourself, in every g++ version
this book supports and at every optimisation level, with
`-D_GLIBCXX_ASSERTIONS`. That is the check g++ 15 turns on by itself for
unoptimised builds.

There is also a way that checks in every build, on every compiler:
`at` in place of `[]`.

```cpp
for (std::size_t i = 0; i <= scores.size(); ++i) {
    sum += scores.at(i);
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o at exercises/24/07-at.cpp
./at
```

Output:

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)

`at` throws an exception, which Chapter 27 explains. Nobody catches it
here, so the program stops. The message is clearer than a crash:
position 3 was asked for, and the size is 3. Use `at` where a wrong
position is possible and the cost of a check does not matter, and `[]`
in loops that cannot go wrong, such as a range-based `for`.

## Looking inside with gdb

Sanitizers find broken rules. They do not find wrong logic.
`exercises/24/04-debug-me.cpp` should print the highest temperature of
-5, -2 and -9. It prints 0.

A **debugger** runs the program step by step and shows the variables.
Compile with `-g` and start gdb. `-q` leaves out gdb's welcome text:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -o debug-me exercises/24/04-debug-me.cpp
gdb -q ./debug-me
```

Output:

    Reading symbols from ./debug-me...

Input:

```text
break highest
```

Output:

    Breakpoint 1 at 0x1299: file exercises/24/04-debug-me.cpp, line 9.

Input:

```text
run
n
```

Output:

    Starting program: /home/budi/Workspace/cpp/debug-me

    This GDB supports auto-downloading debuginfo from the following URLs:
      <https://debuginfod.ubuntu.com>
    Enable debuginfod for this session? (y or [n]) n
    Debuginfod has been disabled.
    To make this setting permanent, add 'set debuginfod enabled off' to .gdbinit.
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

    Breakpoint 1, highest (values=std::vector of length 3, capacity 3 = {...})
        at exercises/24/04-debug-me.cpp:9
    9	int highest(const std::vector<int>& values) {

Input:

```text
next
```

Output:

    10	    int best = 0;

Input:

```text
print best
```

Output:

    $1 = 1431655638

Input:

```text
next
```

Output:

    11	    for (int value : values) {

Input:

```text
next
```

Output:

    12	        if (value > best) {

Input:

```text
print value
```

Output:

    $2 = -5

Input:

```text
print best
```

Output:

    $3 = 0

Input:

```text
quit
y
```

Output:

    A debugging session is active.

    	Inferior 1 [process 108816] will be killed.

    Quit anyway? (y or n) y

gdb shows the line that will run **next**. At the first `print best`, the
line `int best = 0;` had not run yet, so `best` held an arbitrary
number. Later it is 0. The first value, -5, is not above 0, and neither
are the others. That is the bug: the starting value should be the first
element, as Chapter 11 said.

gdb asks two questions in this session, and the `Input:` blocks hold
the answers. After `run`, gdb on Ubuntu offers to download debugging
information for the system libraries from the internet. You do not
need it: answer `n`, or press Enter, which picks the answer in brackets.
After `quit`, it asks whether to stop the program that is still
running: answer `y`. To stop the debuginfod question for good, add the
line that gdb names to the file `.gdbinit` in your home folder:

```bash
echo 'set debuginfod enabled off' >> ~/.gdbinit
```

| Command | Short | Does |
|---|---|---|
| `break name` | `b` | stop when the function starts, or `break 12` for a line |
| `run` | `r` | start the program |
| `next` | `n` | run one line |
| `step` | `s` | the same, but go into functions |
| `print x` | `p` | show a value |
| `backtrace` | `bt` | which function called which |
| `continue` | `c` | run on to the next stop |
| `finish` | `fin` | run to the end of the current function, and show what it returns |
| `quit` | `q` | leave |

Pressing Enter on an empty line repeats the last command, which saves
typing `next` again and again. `-g` is what makes all of this work: it
stores the names of variables and the line numbers in the program. A
program compiled without `-g` can still be run in gdb, but you see only
addresses.

### When a program crashes

When a program crashes, run it in gdb and type `bt`. You see the line of
the crash at once. `exercises/24/08-crash.cpp` prints the scores of two
players, and the second one is not in the list:

```cpp
void print_score(const Player* player) {
    std::cout << player->score << " points for " << player->name << std::endl;
}

int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};
    print_score(find_player(players, "Arif"));
    print_score(find_player(players, "Sari"));
```

Compile it with `-g` and run it in gdb. This session assumes that you
added the `.gdbinit` line. Without it, gdb asks about debuginfod again
after `run`; answer `n`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -o crash exercises/24/08-crash.cpp
gdb -q ./crash
```

Output:

    Reading symbols from ./crash...

Input:

```text
run
```

Output:

    Starting program: /home/budi/Workspace/cpp/crash
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".
    95 points for Arif

    Program received signal SIGSEGV, Segmentation fault.
    0x0000555555556402 in print_score (player=0x0) at exercises/24/08-crash.cpp:25
    25	    std::cout << player->score << " points for " << player->name << std::endl;

Input:

```text
bt
```

Output:

    #0  0x0000555555556402 in print_score (player=0x0)
        at exercises/24/08-crash.cpp:25
    #1  0x0000555555556679 in main () at exercises/24/08-crash.cpp:31

Input:

```text
quit
y
```

Output:

    A debugging session is active.

    	Inferior 1 [process 108875] will be killed.

    Quit anyway? (y or n) y

`run` starts the program. It prints the first line, then gdb stops it at
the `SIGSEGV`, the signal that the system sends for a bad memory access.
gdb shows the line and the function, with its parameters:
`player=0x0` is `nullptr`. `bt` then lists the calls that led there,
innermost first. `#1` says that `main` called `print_score` on line
31, the call for Sari. The bug is in `main`, which did not check the
result of `find_player`.

VS Code can do the same with its own buttons, through the C/C++
extension. It runs gdb in the background and shows the variables in a
panel.

## Printing values

The oldest method still works. Print the values you want to see, and
compare them with what you expect. Write such lines to `std::cerr`, the
error stream. It is not buffered, so a line appears even if the program
crashes right after it, and you can separate it from the normal output:

```cpp
int highest(const std::vector<int>& values) {
    int best = 0;
    for (int value : values) {
        std::cerr << "value " << value << ", best " << best << "\n";
        if (value > best) {
            best = value;
        }
    }
    return best;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o print-debug exercises/24/09-print-debug.cpp
./print-debug
```

Output:

    value -5, best 0
    value -2, best 0
    value -9, best 0
    0

```bash
./print-debug 2>/dev/null
```

Output:

    0

The three debug lines show at once that `best` never changes. With
`2>/dev/null`, the shell throws the error stream away and only the
normal output remains. Remove the debug lines when the bug is fixed.

| Method | Good for | Weak point |
|---|---|---|
| warnings, `-Wall -Wextra` | simple patterns, before running | sees one function at a time |
| sanitizers | memory errors, overflow, leaks | only on the paths that run |
| `at`, `-D_GLIBCXX_ASSERTIONS` | positions outside a container | only library containers |
| gdb | crashes, following the logic step by step | needs `-g`, takes practice |
| printing to `std::cerr` | a quick look at a few values | must be removed afterwards |
| `assert` | stating what must be true | removed in release builds |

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

int main() {
    std::cout << average({4, 6}) << "\n";
    std::cout << average({}) << "\n";
```

    5
    assert: exercises/24/05-assert.cpp:11: double average(const std::vector<int>&): Assertion `!values.empty()' failed.
    Aborted (core dumped)

If it is false, the program stops and names the file and line. Use
`assert`, from `<cassert>`, for mistakes of the programmer. For mistakes
of the user, such as wrong input, give a message instead.

An assertion is also documentation. `assert(!values.empty())` tells the
next reader that `average` must never be called with an empty vector.
That is the job of whoever calls it.

Release builds usually define `NDEBUG`, and then every `assert` is
removed from the program:

```bash
g++ -std=c++20 -DNDEBUG -o assert-off exercises/24/05-assert.cpp
./assert-off
```

Output:

    5
    -nan

Without the check, the empty average is 0.0 / 0.0, which is "not a
number", printed as `-nan`. So never put work that must happen inside
an `assert`. `assert(load(file))` loads nothing in a release build.

## A method

1. **Repeat it.** Find an input that always shows the bug. A bug you can
   produce on demand is half solved.
2. **Make it small.** Remove everything that is not needed. Each piece
   you remove that does not change the bug is one less place to look.
3. **Look, do not guess.** Use a sanitizer, the debugger, or print the
   values. Changing code at random until it works usually hides the bug
   instead of fixing it.
4. **Explain it** before you change anything. If you cannot say why the
   program does what it does, you do not know yet whether your change
   fixes it.
5. **Fix it, then test the same input again.** Then test the inputs
   that worked before, to see that the fix broke nothing.

::: try-this
Fix `exercises/24/04-debug-me.cpp`, and run it in gdb again to see
`best` change.
:::

::: try-this
Compile `exercises/24/02-overflow.cpp` with `long long product` and the
sanitizers. Then change the loop to go to 21 and run it again. How far
does `long long` go?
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
