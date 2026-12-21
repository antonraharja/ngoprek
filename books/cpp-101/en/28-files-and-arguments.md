# 28. Files and arguments

Everything a program remembers is gone when it ends, unless it writes it
to a file. And real tools do not ask questions. They take their
instructions from the command line.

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
works, also the ones you wrote for your own types.

- Opening an existing file this way **empties it**. To add at the end,
  open it with `std::ofstream file("scores.txt", std::ios::app);`.
- Test the file after opening it. It may be impossible to write there.
- The file closes itself when `file` goes out of scope. That is RAII.

The file appears in the folder from which you run the program.

## Reading a file

```cpp
std::ifstream file("scores.txt");
if (!file) {
    std::cerr << "cannot open scores.txt\n";
    return 1;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o write exercises/28/01-write.cpp
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o read exercises/28/02-read.cpp
    $ ./write
    saved
    $ echo "Sari eighty" >> scores.txt
    $ ./read
    Keiko has 88
    Arif has 79
    scores.txt:3: expected NAME SCORE

(`echo ... >> scores.txt` adds a line from the terminal.)

The pattern has two steps. `std::getline` reads one line, and a
`std::istringstream` takes that line apart. With one bad line, only that
line is lost. If you read the whole file with `file >> name >> score`,
everything after the first mistake would be gone.

A message such as `scores.txt:3:` names the file and the line, exactly
like the compiler does.

## std::cerr and the exit status

A program has two outputs. `std::cout` is for results and `std::cerr`
for messages. In the terminal they look the same, but the shell can
separate them: `./read > out.txt` writes the results to a file, and the
messages still appear on the screen.

`return 0;` in `main` means success. Any other number means failure.
Other programs and scripts look at it. In the terminal, `echo $?` shows
the one of the last program.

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o arguments exercises/28/03-arguments.cpp
    $ ./arguments one "two words" 3
    program: ./arguments
    argument: one
    argument: two words
    argument: 3

`argc` is the number of words, including the name of the program.
`argv` holds them, in an old C form. The first line of the program puts
all but the name in a vector of strings, and from there on you can
forget about `argc` and `argv`.

Arguments are always text. `"3"` is a string, so use `parse_int` from
Chapter 27 when you need the number. Quotes in the shell keep words
together.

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o count exercises/28/04-count.cpp
    $ ./count scores.txt
    3 lines, 6 words
    $ ./count nothing.txt
    ./count: cannot open nothing.txt
    $ echo $?
    1
    $ ./count
    usage: ./count FILE

These are good manners for a command-line tool:

- Wrong use prints a line starting with `usage:`.
- Errors go to `std::cerr` and name the file.
- The exit status says whether it worked.

The header `<filesystem>` has functions for files and folders, such as
`std::filesystem::exists(path)`, `remove` and `create_directory`.

::: try-this
Delete `scores.txt` with `rm scores.txt` and run `./read`. Then run
`./read; echo $?`.
:::

## Homework

Compile from the `cpp-work` folder and run the programs with arguments.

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

Open `exercises/28/homework/04-csv.cpp`. The file
`exercises/28/homework/sales.csv` has a product, a quantity and a price
on each line, after a first line with the column names. Print the total for each product. Report broken lines with
their number and continue. `std::getline(in, text, ',')` reads up to the
next comma.
:::

Stuck or finished? Open the
[homework solutions page](28-files-and-arguments-solutions.html).
