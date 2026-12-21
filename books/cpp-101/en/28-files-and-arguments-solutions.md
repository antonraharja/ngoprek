# 28. Files and arguments — Homework solutions

The solution files are in `exercises/28/homework/solutions/`.

## Problem 1 — Number the lines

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o number-lines exercises/28/homework/solutions/01-number-lines.cpp
    $ ./number-lines exercises/28/homework/sales.csv
       1  product,quantity,price
       2  noodles,3,12000
       3  tea,10,5000
       4  noodles,1,12000
       5  rice,two,14000
       6  tea,4,5500

A `for` loop may have a read as its condition. It stops when there are
no more lines.

## Problem 2 — Search

**How to think about it.** The same loop with an `if`. A `bool`
remembers whether anything was found, for the exit status.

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o search exercises/28/homework/solutions/02-search.cpp
    $ ./search tea exercises/28/homework/sales.csv
    3: tea,10,5000
    6: tea,4,5500

You have written a small `grep`, one of the most used Linux tools. It
uses the same exit statuses.

## Problem 3 — Notes

**How to think about it.** The number of arguments decides what to do.
Adding needs `std::ios::app`, or each new note would erase the others.

```cpp
std::ofstream file(path, std::ios::app);
file << argv[1] << "\n";
file.close();
if (!file) {
    std::cerr << argv[0] << ": cannot write " << path << "\n";
    return 1;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o notes exercises/28/homework/solutions/03-notes.cpp
    $ ./notes "buy milk"
    $ ./notes "call Arif"
    $ ./notes
    - buy milk
    - call Arif
    $ ./notes buy milk
    usage: ./notes ["TEXT"]

Without quotes, the shell passes two arguments. The program refuses
them, rather than guess.

`file.close()` makes sure everything is written, and only then is the
file tested. That catches both a failed open and a
failed write.

## Challenge — CSV report

**How to think about it.** For each line: split it, check it, add it to
a map. Read all three fields as text and convert with `parse_int`. Then
a broken number cannot disturb anything else.

```cpp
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

    exercises/28/homework/sales.csv:5: skipped: rice,two,14000
    noodles        48000
    tea            72000

**Common mistakes.**

- `int` for the total. Prices in rupiah reach 2 billion sooner than you
  think.
- Reading the last field with `','` as well. It works here, but the last
  field should run to the end of the line.
