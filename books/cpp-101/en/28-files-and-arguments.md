# 28. Files and arguments

Everything a program remembers is gone when it ends, unless it writes it
to a file. And real tools do not ask questions. They take their
instructions from the command line.

Both come down to text. A file is a sequence of characters on the disk,
and the arguments of a program are a few words of text that the shell
hands over when it starts the program. This chapter shows how to write
and read files, how to get at the arguments, and the habits that make a
small program behave like a proper tool.

## Writing a file

```cpp
std::ofstream file("scores.txt");
if (!file) {
    std::cerr << "cannot write scores.txt\n";
    return 1;
}
file << "Keiko 88\n";
file << "Arif 79\n";
std::cout << "saved\n";
```

`std::ofstream` from `<fstream>` is an output like `std::cout`, so `<<`
works, including the ones you wrote for your own types.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o write exercises/28/01-write.cpp
./write
```

Output:

    saved

```bash
cat scores.txt
```

Output:

    Keiko 88
    Arif 79

`cat` prints a file in the terminal. The file holds exactly what the
program sent with `<<`, including the `\n` at the end of each line. It
is plain text, so you can also open it in VS Code.

- Opening an existing file this way **empties it**. To add at the end,
  open it with `std::ofstream file("scores.txt", std::ios::app);`.
- Test the file after opening it. It may be impossible to write there.
- The file closes itself when `file` goes out of scope. That is RAII.

The file appears in the folder from which you run the program.

### Adding to a file

`std::ios::app` stands for "append". `exercises/28/05-append.cpp` adds
one line each time it runs:

```cpp
std::ofstream file("log.txt", std::ios::app);
if (!file) {
    std::cerr << "cannot write log.txt\n";
    return 1;
}
file << "the program ran\n";
std::cout << "added a line to log.txt\n";
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o append exercises/28/05-append.cpp
./append
```

Output:

    added a line to log.txt

```bash
./append
```

Output:

    added a line to log.txt

```bash
cat log.txt
```

Output:

    the program ran
    the program ran

Without `std::ios::app`, `log.txt` would hold one line after any number
of runs, because each run would first empty it.

### When opening fails

A file cannot be created in a folder that does not exist, in a folder
where you have no permission to write, or on a full disk.
`exercises/28/06-open-fail.cpp` tries the first:

```cpp
std::ofstream file("no-such-folder/scores.txt");
if (!file) {
    std::cerr << "cannot write no-such-folder/scores.txt\n";
    return 1;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o open-fail exercises/28/06-open-fail.cpp
./open-fail
```

Output:

    cannot write no-such-folder/scores.txt

Without the test, the program would go on, every `<<` would do
nothing, and the program would end as if all went well. A stream that
has failed stays failed and ignores everything after. `if (!file)`
asks the stream whether it is still in a good state.

### When the data reaches the disk

`<<` does not write every character to the disk at once. That would be
slow. The stream collects text in a **buffer**, a piece of memory, and
writes it in large blocks: when the buffer is full, when the file is
closed, and at a few other moments. This is why the file closes itself
at the end of the scope: closing writes what is still in the buffer.

You do not have to do anything about it, with one exception. A
problem such as a full disk only shows up when the buffer is really
written. A program that must know whether everything was saved calls
`file.close()` and tests `file` after that. The Notes homework and the
final project do so.

## Reading a file

```cpp
std::ifstream file("scores.txt");
if (!file) {
    std::cerr << "cannot open scores.txt\n";
    return 1;
}

std::string line;
int line_number = 0;
while (std::getline(file, line)) {
    ++line_number;
    std::istringstream fields(line);
    std::string name;
    int score = 0;
    if (fields >> name >> score) {
        std::cout << name << " has " << score << "\n";
    } else {
        std::cerr << "scores.txt:" << line_number << ": expected NAME SCORE\n";
    }
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o read exercises/28/02-read.cpp
echo "Sari eighty" >> scores.txt
echo "Budi 91" >> scores.txt
./read
```

Output:

    Keiko has 88
    Arif has 79
    scores.txt:3: expected NAME SCORE
    Budi has 91

(`echo ... >> scores.txt` adds a line from the terminal.)

The pattern has two steps. `std::getline` reads one line, and a
`std::istringstream` takes that line apart. With one bad line, only that
line is lost. If you read the whole file with `file >> name >> score`,
everything after the first mistake would be gone.

`std::istringstream`, from the header `<sstream>`, is an input stream
that reads from a string in place of the keyboard or a file.
`std::istringstream fields(line);` makes one that holds a copy of
`line`. After that, `fields >> name >> score` works exactly like
`std::cin >> name >> score`, and it fails the same way when the text
does not fit. The program needs `#include <sstream>` for it.

`while (std::getline(file, line))` works because `std::getline` returns
the stream, and a stream in a condition is true while it is in a good
state. At the end of the file, the read fails, the stream is no longer
good, and the loop stops. Follow it for the file above:

| Round | `line` | `fields >> name >> score` | Printed |
|---|---|---|---|
| 1 | `Keiko 88` | succeeds | `Keiko has 88` |
| 2 | `Arif 79` | succeeds | `Arif has 79` |
| 3 | `Sari eighty` | fails at `eighty` | the message, to `std::cerr` |
| 4 | `Budi 91` | succeeds | `Budi has 91` |
| 5 | nothing left: `getline` fails | | the loop ends |

The failure in round 3 happens in `fields`, the stream made from that
one line. `file` itself is still fine, so the next round reads the next
line. Each line gets a new `fields`, so the failure does not carry over.

A message such as `scores.txt:3:` names the file and the line, exactly
like the compiler does.

::: warn
A file written by an editor on Windows may end each line with two
characters, `\r\n`, in place of `\n`. `std::getline` removes only the
`\n`, so every `line` ends with an invisible `\r`. `>>` treats it like
a space, so `02-read.cpp` still works, but `parse_int("12000\r")` from
Chapter 27 returns nothing, and comparing `line` with `"Keiko 88"`
gives `false`. The CSV report in the homework then skips every line of
such a file as broken. `cat -A scores.txt` shows the `\r` as `^M` before
the `$` that marks the end of each line. In VS Code, the status bar
shows `CRLF` or `LF` for the open file; click it, choose `LF` and save.
Files you create in the WSL terminal or in VS Code connected to WSL use
`LF` already.
:::

### The other way, and why not

`exercises/28/07-read-words.cpp` reads the same file without lines:

```cpp
std::string name;
int score = 0;
while (file >> name >> score) {
    std::cout << name << " has " << score << "\n";
}
std::cout << "stopped\n";
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o read-words exercises/28/07-read-words.cpp
./read-words
```

Output:

    Keiko has 88
    Arif has 79
    stopped

`>>` does not care about lines. It reads `Sari`, then tries to read
`eighty` into an `int`, and fails. Now the stream of the whole file is
in a failed state, and every read after that fails too. `Budi` is never
reached, and there is no message. For files that people edit by hand,
read lines.

### Where the program looks

`"scores.txt"` is a **relative path**. It is looked up in the current
folder of the terminal, not in the folder where the program file is.
Run the same program from another folder:

```bash
cd exercises
../read
```

Output:

    cannot open scores.txt

```bash
cd ..
```

`../read` runs the program from the folder above, while the current
folder is `exercises`. There is no `scores.txt` in `exercises`, so the
program reports it. A path that starts with `/`, such as
`/home/budi/Workspace/cpp/scores.txt`, is an **absolute path** and works from
every folder. Hard-coding one in a program is a bad idea, because the
program then only works on one computer. Take the path as an argument,
as the next sections show.

## std::cerr and the exit status

A program has two outputs. `std::cout` is for results and `std::cerr`
for messages. In the terminal they look the same, but the shell can
separate them: `./read > out.txt` writes the results to a file, and the
messages still appear on the screen.

```bash
./read > out.txt
```

Output:

    scores.txt:3: expected NAME SCORE

```bash
cat out.txt
```

Output:

    Keiko has 88
    Arif has 79
    Budi has 91

```bash
./read 2> errors.txt
```

Output:

    Keiko has 88
    Arif has 79
    Budi has 91

```bash
cat errors.txt
```

Output:

    scores.txt:3: expected NAME SCORE

`>` sends `std::cout` to a file, and `2>` sends `std::cerr`. The numbers
are how the system calls the two: 1 for the normal output, 2 for the
errors. This is why errors belong in `std::cerr`. A user who saves the
results of a program in a file still sees the messages, and a file full
of results does not get error messages mixed into it.

`return 0;` in `main` means success. Any other number means failure.
Other programs and scripts look at it. In the terminal, `echo $?` shows
that number for the last program that ran.

```bash
./open-fail; echo $?
```

Output:

    cannot write no-such-folder/scores.txt
    1

```bash
./append; echo $?
```

Output:

    added a line to log.txt
    0

```bash
./open-fail && echo "this only runs after a success"
```

Output:

    cannot write no-such-folder/scores.txt

```bash
./append && echo "this only runs after a success"
```

Output:

    added a line to log.txt
    this only runs after a success

`;` runs two commands one after the other. `&&` runs the second only
if the first succeeded, which means: returned 0. Scripts and build
tools are built on this. In the next chapter, `ctest` decides whether a
test passed by looking at nothing but this number.

## Arguments

When you type `g++ -o hello hello.cpp`, the words after `g++` are its
**arguments**. Your program gets them too:

```cpp
int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);

    std::cout << "program: " << argv[0] << "\n";
    for (const std::string& argument : arguments) {
        std::cout << "argument: " << argument << "\n";
    }
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o arguments exercises/28/03-arguments.cpp
./arguments one "two words" 3
```

Output:

    program: ./arguments
    argument: one
    argument: two words
    argument: 3

`argc` is the number of words, including the name of the program.
`argv` holds them, in an old C form. The first line of the program puts
all but the name in a vector of strings, and from there on the program
works with the vector. `argv[0]` stays useful for messages, as the
complete tool below shows.

For `./arguments one "two words" 3`, the program receives:

| | `argv[0]` | `argv[1]` | `argv[2]` | `argv[3]` |
|---|---|---|---|---|
| text | `./arguments` | `one` | `two words` | `3` |

`argc` is 4. `argv + 1` points at `argv[1]` and `argv + argc` just past
the last one, so the vector gets the three real arguments. `argv[0]`
is the program as it was typed, which makes it useful in messages such
as `usage: ./count FILE`.

The shell prepares the words before the program starts. Quotes in the
shell keep words together, and are gone by the time the program sees
the text. A `*` is replaced by the names of the matching files:

```bash
./arguments exercises/28/homework/*.cpp
```

Output:

    program: ./arguments
    argument: exercises/28/homework/01-number-lines.cpp
    argument: exercises/28/homework/02-search.cpp
    argument: exercises/28/homework/03-notes.cpp
    argument: exercises/28/homework/04-csv.cpp

The program never saw the `*`. It received four file names. This is how
`g++ *.cpp` compiles every source file in a folder: `g++` gets a list of
names.

### Arguments that are numbers

Arguments are always text. `"3"` is a string, so use `parse_int` from
Chapter 27 when you need the number. `exercises/28/08-repeat.cpp` prints
a text a number of times:

```cpp
int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.size() != 2) {
        std::cerr << "usage: " << argv[0] << " COUNT TEXT\n";
        return 1;
    }
    std::optional<int> count = parse_int(arguments[0]);
    if (!count || *count < 1) {
        std::cerr << argv[0] << ": COUNT must be a whole number above 0, not " << arguments[0] << "\n";
        return 1;
    }
    for (int i = 0; i < *count; ++i) {
        std::cout << arguments[1] << "\n";
    }
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o repeat exercises/28/08-repeat.cpp
./repeat 3 hello
```

Output:

    hello
    hello
    hello

```bash
./repeat three hello
```

Output:

    ./repeat: COUNT must be a whole number above 0, not three

```bash
./repeat 0 hello
```

Output:

    ./repeat: COUNT must be a whole number above 0, not 0

```bash
./repeat
```

Output:

    usage: ./repeat COUNT TEXT

Every way the arguments can be wrong gets its own check, and every
message says what was expected. `*count < 1` refuses 0 and negative
numbers, which `parse_int` accepts, because they make no sense as a
count.

## A complete tool

```cpp
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    const std::string path = argv[1];

    std::ifstream file(path);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << path << "\n";
        return 1;
    }

    int lines = 0;
    int words = 0;
    std::string line;
    while (std::getline(file, line)) {
        ++lines;
        std::istringstream in(line);
        std::string word;
        while (in >> word) {
            ++words;
        }
    }
    std::cout << lines << " lines, " << words << " words\n";
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o count exercises/28/04-count.cpp
./count scores.txt
```

Output:

    4 lines, 8 words

```bash
./count nothing.txt; echo $?
```

Output:

    ./count: cannot open nothing.txt
    1

```bash
./count
```

Output:

    usage: ./count FILE

These are good manners for a command-line tool:

- Wrong use prints a line starting with `usage:`.
- Errors go to `std::cerr` and name the file.
- The exit status says whether it worked.

`count` checks its input in the order in which things can go wrong:
first the number of arguments, then whether the file can be opened,
and only then does it start the real work. Each check that fails ends
`main` with `return 1`, so the real work further down never has to
wonder whether the file is open. This shape, checks first and work
after, appears in most command-line tools.

`count` uses the two-step pattern again, with a different inner loop:
`while (in >> word)` reads the words of one line until the line is used
up. For a line, `>>` running out is the normal end, not a mistake.

### Files and folders

The header `<filesystem>` has functions for files and folders, such as
`std::filesystem::exists(path)`, `remove` and `create_directory`.
`exercises/28/09-filesystem.cpp` asks about each argument:

```cpp
for (const std::string& argument : arguments) {
    const std::filesystem::path path = argument;
    if (!std::filesystem::exists(path)) {
        std::cout << argument << ": does not exist\n";
    } else if (std::filesystem::is_directory(path)) {
        std::cout << argument << ": a folder\n";
    } else {
        std::cout << argument << ": a file of " << std::filesystem::file_size(path)
                  << " bytes\n";
    }
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o filesystem exercises/28/09-filesystem.cpp
./filesystem scores.txt exercises nothing.txt
```

Output:

    scores.txt: a file of 37 bytes
    exercises: a folder
    nothing.txt: does not exist

`std::filesystem::path` holds a path and knows about `/` between
folders. `file_size` gives the size in bytes. `scores.txt` has 4 lines
with 37 characters, newlines included.

::: warn
`std::filesystem::remove` deletes a file for good. There is no
wastebasket. Test such a program on a copy of your data, or in a folder
made for the test.
:::

## Common mistakes

| Mistake | What you see | Fix |
|---|---|---|
| opening for writing without `std::ios::app` | earlier contents are gone | open with `std::ios::app` |
| no test after opening | nothing happens, no message | `if (!file)` with a message to `std::cerr` |
| running from another folder | `cannot open scores.txt` | run from the folder with the file, or take the path as an argument |
| `file >> a >> b` for a whole file | everything after the first bad line is missing | read lines with `std::getline`, then split |
| errors on `std::cout` | messages end up in the file of results | write them to `std::cerr` |
| `return 0` after an error | scripts believe it worked | return 1 |
| `argv[1]` without checking `argc` | undefined behaviour when the argument is missing | check the number of arguments first |

::: try-this
Delete `scores.txt` with `rm scores.txt` and run `./read`. Then run
`./read; echo $?`.
:::

::: try-this
Run `./count exercises/28/02-read.cpp`, and then
`wc -l -w exercises/28/02-read.cpp`. `wc` is the tool that `count`
imitates. Do the numbers agree?
:::

::: try-this
Run `./arguments "*"` and `./arguments *`. Explain the difference.
:::

## Homework

Compile from the `~/Workspace/cpp` folder and run the programs with arguments.

::: homework
### Problem 1 — Number the lines

Open `exercises/28/homework/01-number-lines.cpp`. The program takes a
file name and prints each line with its number in front.

### Problem 2 — Search

Open `exercises/28/homework/02-search.cpp`. `./search TEXT FILE` prints
all lines that contain the text, with their numbers. The exit status is
0 if something was found, 1 if not, and 2 for an error.

### Problem 3 — Notes

Open `exercises/28/homework/03-notes.cpp`. `./notes "buy milk"` adds a
line to `notes.txt`. `./notes` without an argument prints all notes.

### Challenge — CSV report

Open `exercises/28/homework/04-csv.cpp`. `./csv FILE` reads a file such
as `exercises/28/homework/sales.csv`, which has a product, a quantity
and a price on each line, after a first line with the column names.
Print the total for each product. Report broken lines with their number and continue.
`std::getline(in, text, ',')` reads up to the next comma.
:::

Stuck or finished? Open the
[homework solutions page](28-files-and-arguments-solutions.html).
