# 28. Files and arguments — Homework solutions

The solution files are in `exercises/28/homework/solutions/`.

## Problem 1 — Number the lines

**How to think about it.** The program has three parts, in the order of
`count` in the chapter: check the arguments, open the file, then the
real work. The real work is the line-by-line loop with a counter that
grows by one per line.

```cpp
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << argv[1] << "\n";
        return 1;
    }
    std::string line;
    for (int number = 1; std::getline(file, line); ++number) {
        std::cout << std::format("{:>4}  {}\n", number, line);
    }
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o number-lines exercises/28/homework/solutions/01-number-lines.cpp
./number-lines exercises/28/homework/sales.csv
```

Output:

       1  product,quantity,price
       2  noodles,3,12000
       3  tea,10,5000
       4  noodles,1,12000
       5  rice,two,14000
       6  tea,4,5500

```bash
./number-lines nothing.csv
```

Output:

    ./number-lines: cannot open nothing.csv

```bash
./number-lines
```

Output:

    usage: ./number-lines FILE

A `for` loop may have a read as its condition. It stops when there are
no more lines.

Read the `for` as three parts, as in Chapter 10: `int number = 1` runs
once at the start, `std::getline(file, line)` is the condition checked
before each round, and `++number` runs after each round. The counter
and the loop belong together, so the `for` keeps them in one line.

`{:>4}` prints the number right-aligned in 4 characters. The numbers
then stay in one column up to line 9999, the way an editor shows line
numbers.

`std::ifstream file(argv[1]);` takes the C-style text directly. The
program uses each argument only once, so the vector of strings from
the chapter is not needed here.

**Common mistakes.**

- `int number = 0` with `++number` before printing in one place and
  after in another. Decide once: here the first line is 1, like the
  compiler counts.
- Printing the usage message with `std::cout`. Then a script that runs
  `./number-lines > out.txt` without a file name gets a file containing
  the usage text, and sees nothing on the screen.

## Problem 2 — Search

**How to think about it.** The same loop with an `if`. A `bool`
remembers whether anything was found, for the exit status.

There are three outcomes, and each gets its own number: found (0), not
found (1), and could not search at all (2). Not finding anything is not
an error. The search worked, the answer is "no". That is why it is not
reported like a missing file.

```cpp
bool found = false;
std::string line;
for (int number = 1; std::getline(file, line); ++number) {
    if (line.find(wanted) != std::string::npos) {
        std::cout << number << ": " << line << "\n";
        found = true;
    }
}
return found ? 0 : 1;
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o search exercises/28/homework/solutions/02-search.cpp
./search tea exercises/28/homework/sales.csv; echo $?
```

Output:

    3: tea,10,5000
    6: tea,4,5500
    0

```bash
./search coffee exercises/28/homework/sales.csv; echo $?
```

Output:

    1

```bash
./search tea nothing.csv; echo $?
```

Output:

    ./search: cannot open nothing.csv
    2

You have written a small `grep`, one of the most used Linux tools. It
uses the same exit statuses. With `-n`, `grep` also prints line numbers:

```bash
grep -n tea exercises/28/homework/sales.csv; echo $?
```

Output:

    3:tea,10,5000
    6:tea,4,5500
    0

```bash
grep -n coffee exercises/28/homework/sales.csv; echo $?
```

Output:

    1

`return found ? 0 : 1;` turns the `bool` into the exit status. `found`
must not be reset inside the loop, and the loop must not stop at the
first match, because every matching line is printed.

`line.find(wanted)` looks for the text anywhere in the line. It is case
sensitive: `Tea` would not match `tea`. `std::string::npos` is the
special value that `find` returns when there is no match, as in
Chapter 7.

**Common mistakes.**

- Returning 1 for "cannot open". Then a script cannot tell "the file
  does not have it" from "the file does not exist".
- `if (line.find(wanted))`. `find` returns a position, and position 0,
  a match at the very start, would count as false. Compare with
  `std::string::npos`.

## Problem 3 — Notes

**How to think about it.** The number of arguments decides what to do.
Adding needs `std::ios::app`, or each new note would erase the others.

| `argc` | Meaning | What the program does |
|---|---|---|
| 1 | only the program name | print all notes |
| 2 | one note | add it to the file |
| more | several words without quotes | refuse, with a usage message |

```cpp
std::ofstream file(path, std::ios::app);
file << argv[1] << "\n";
file.close();
if (!file) {
    std::cerr << argv[0] << ": cannot write " << path << "\n";
    return 1;
}
```

`rm -f notes.txt` removes the notes of earlier runs, so the list starts
empty:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o notes exercises/28/homework/solutions/03-notes.cpp
rm -f notes.txt
./notes "buy milk"
./notes "call Arif"
./notes
```

Output:

    - buy milk
    - call Arif

```bash
./notes buy milk
```

Output:

    usage: ./notes ["TEXT"]

Without quotes, the shell passes two arguments. The program refuses
them, rather than guess.

`file.close()` makes sure everything is written, and only then is the
file tested. That catches both a failed open and a
failed write.

Reading the notes before any exist is not an error here. `std::ifstream`
fails to open `notes.txt`, the loop reads nothing, and the program
prints nothing. For a notes program, "no notes yet" is a normal state.
A program for which the file must exist, such as `count`, should report
it.

`exercises/28/homework/solutions/03-notes-wrong.cpp` opens the file
without `std::ios::app`. It is run in a separate folder here, so that it
does not touch the notes above:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o notes-wrong exercises/28/homework/solutions/03-notes-wrong.cpp
mkdir -p wrong-notes
cd wrong-notes
../notes-wrong "buy milk"
../notes-wrong "call Arif"
../notes-wrong
```

Output:

    - call Arif

```bash
cd ..
```

Each run empties the file before writing, so only the last note is
left. The program reports no error, because nothing failed: it did
exactly what it was told.

**Common mistakes.**

- Testing `file` right after opening and never after writing. A full
  disk would then go unnoticed.
- Joining all arguments into one note. It looks friendly, but with two spaces between
  `buy` and `milk`, the note would be saved with one, and a `*` would
  be replaced by file names before the program sees it. Quotes are the
  honest way.

## Challenge — CSV report

**How to think about it.** For each line: split it, check it, add it to
a map. Read all three fields as text and convert with `parse_int`. Then
a broken number cannot disturb anything else. The path comes from the
command line, with the same checks as `count` in the chapter.

```cpp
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

std::map<std::string, long long> totals;
std::string line;
std::getline(file, line);  // skip the header
for (int number = 2; std::getline(file, line); ++number) {
    std::istringstream in(line);
    std::string product;
    std::string quantity_text;
    std::string price_text;
    std::getline(in, product, ',');
    std::getline(in, quantity_text, ',');
    std::getline(in, price_text);

    auto quantity = parse_int(quantity_text);
    auto price = parse_int(price_text);
    if (product.empty() || !quantity || !price) {
        std::cerr << path << ":" << number << ": skipped: " << line << "\n";
        continue;
    }
    totals[product] += static_cast<long long>(*quantity) * *price;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o csv exercises/28/homework/solutions/04-csv.cpp
./csv exercises/28/homework/sales.csv
```

Output:

    exercises/28/homework/sales.csv:5: skipped: rice,two,14000
    noodles        48000
    tea            72000

Follow the file line by line:

| Line | Text | `quantity` | `price` | What happens |
|---|---|---|---|---|
| 1 | `product,quantity,price` | | | skipped before the loop |
| 2 | `noodles,3,12000` | 3 | 12000 | noodles: 36000 |
| 3 | `tea,10,5000` | 10 | 5000 | tea: 50000 |
| 4 | `noodles,1,12000` | 1 | 12000 | noodles: 48000 |
| 5 | `rice,two,14000` | empty | 14000 | reported, skipped |
| 6 | `tea,4,5500` | 4 | 5500 | tea: 72000 |

The loop counter starts at 2, because the first line was read before
the loop. Then the message for the broken line names line 5, which is
what an editor shows. The message starts with the path as it was typed,
like the messages of the compiler. Rice does not appear in the totals at all: its
only line was broken.

`totals[product] += ...` works for a product that is not in the map
yet, because `[]` on a `std::map` creates the entry with the value 0,
as in Chapter 15. The map is sorted by key, so the products come out
in alphabetical order.

`static_cast<long long>(*quantity) * *price` converts before
multiplying. Two `int`s multiplied give an `int`, and if the product
were too large for an `int`, the overflow would happen before the
result is stored in the `long long`.

**Common mistakes.**

- `int` for the total. Prices in rupiah reach 2 billion sooner than you
  think.
- Reading the last field with `','` as well. It works here, but the last
  field should run to the end of the line.
- Not skipping the first line. It is reported as broken, because
  `quantity` is not a number, which is a sign that the header was
  treated as data.
- `std::stoi` in place of `parse_int`. `std::stoi("2x")` gives 2, so a
  typing mistake in the file would be counted, not reported.
