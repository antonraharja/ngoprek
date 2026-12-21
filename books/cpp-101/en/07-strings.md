# 07. Strings

`std::string` holds text of any length. It grows and shrinks as needed
and comes with functions for searching and cutting.

A string is a row of `char`s, one after the other, each with its own
position. The string also remembers how many characters it holds. That
is how it can tell you its length at once, and how it knows where the
text ends. When you add text, the string makes room by itself, so you
never have to decide in advance how long it can get.

The ideas you need for the rest of the book are: joining, measuring and
indexing a string, comparing two strings, `find`, `substr` and
`replace` with the check for `npos`, and converting between text and
numbers. Two paragraphs only explain why something odd happens: why
`"Level " + 5` prints a space, and what `npos + 1` does. They are
marked; skip them on a first reading if the chapter feels like a lot.
The homework does not need them.

## Joining, measuring, indexing

From `exercises/07/01-strings.cpp`:

```cpp
std::string first = "Keiko";
std::string last = "Tanaka";

std::string full = first + " " + last;
full += "!";

std::cout << full << "\n";
std::cout << "length: " << full.size() << "\n";
std::cout << "first character: " << full[0] << "\n";
std::cout << "last character: " << full.back() << "\n";

full[0] = 'R';
```

The complete program prints `full` once more after the last line.

Output:

    Keiko Tanaka!
    length: 13
    first character: K
    last character: !
    Reiko Tanaka!

- `+` joins strings, and `+=` adds to the end.
- `full.size()` is the number of characters. The dot means "call this
  function on this string". Such a function is a **member function**.
- `full[0]` is the first character. **Counting starts at 0**, so the
  last one is at position `full.size() - 1`. `full.back()` is shorter.
- `full[0] = 'R';` replaces one character. A single character is a
  `char`, so it has single quotes.

The positions of `"Keiko Tanaka!"` look like this:

| Position | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Character | K | e | i | k | o | (space) | T | a | n | a | k | a | ! |

There are 13 characters, at positions 0 to 12. The space is a character
like any other and is counted. Why start at 0? The position says how
far a character is from the start. The first one is 0 steps away.
Almost every programming language counts this way, so it is worth
getting used to.

::: warn
`full[100]` on a short string is undefined behaviour. The program may
print garbage, crash, or appear to work. `full.at(100)` checks the
position and stops the program with an error message instead.
:::

`[]` does not check, because checking takes a little time on every
access, and C++ lets you decide whether you want to pay it. `at()`
checks. From `exercises/07/04-at.cpp`, a five-letter word:

```cpp
std::string word = "Keiko";
std::cout << word.at(4) << "\n";
std::cout << word.at(5) << "\n";
std::cout << "not reached\n";
```

Output:

    o
    terminate called after throwing an instance of 'std::out_of_range'
      what():  basic_string::at: __n (which is 5) >= this->size() (which is 5)
    Aborted (core dumped)

Position 4 is the last letter, `o`. Position 5 is one past the end. The
message says exactly that: the position, 5, is not smaller than the
size, 5. The program stops there and the last line never runs.
`Aborted (core dumped)` comes from the shell. It reports that the
program did not end normally. A
program that stops with a clear message is much easier to fix than one
that continues with garbage. Chapter 27 shows how to catch such an
error instead of stopping.

`+` needs at least one `std::string`. `"Level " + 5` compiles and does
something else entirely, because quoted text alone is not a
`std::string`. Convert the number first, as shown below.

From `exercises/07/05-text-plus-number.cpp`:

```cpp
std::cout << "[" << "Level " + 5 << "]\n";
std::cout << "[" << "Level " + std::to_string(5) << "]\n";

std::string label = "Level ";
label += std::to_string(5);
std::cout << "[" << label << "]\n";
```

Output:

    [ ]
    [Level 5]
    [Level 5]

The first line printed a single space, not `Level 5`, and g++ gives no
warning. The other two lines convert the number to text with
`std::to_string`, and then `+` joins two pieces of text.

*Detail; you can skip this paragraph on a first reading.* Quoted text
is the basic text type from Chapter 5, which only knows where its first
character is. `+ 5` moves that position 5 characters forward, to the
space after `Level`, and printing starts there.

Two pieces of quoted text cannot be joined with `+` at all. From
`exercises/07/06-two-literals-error.cpp`:

    exercises/07/06-two-literals-error.cpp: In function ‘int main()’:
    exercises/07/06-two-literals-error.cpp:11:38: error: invalid operands of types ‘const char [8]’ and ‘const char [6]’ to binary ‘operator+’
       11 |     std::string greeting = "Hello, " + "Keiko";
          |                            ~~~~~~~~~ ^ ~~~~~~~
          |                            |           |
          |                            |           const char [6]
          |                            const char [8]

Neither side is a `std::string`, so there is no `+` that joins them.
The fix is to make one side a `std::string`. Writing the two pieces as
one piece of text, `"Hello, Keiko"`, works too.

*Detail; you can skip this paragraph on a first reading.* `const char
[8]` is the type of `"Hello, "`: 8 characters, the seven you see plus
an invisible end marker. In Chapter 5 the same kind of text showed up
as `const char*`. Both names describe quoted text: `const char [8]` is
the row of characters itself. When it is stored with `auto`, or when a
number is added to it as in `"Level " + 5`, C++ uses only the position
of its first character, which is the `const char*`.

## Comparing strings

`==` is true when two strings have exactly the same characters, and
`!=` when they differ. From `exercises/07/07-compare.cpp`:

```cpp
std::string password = "dragon7";

std::cout << std::boolalpha;
std::cout << (password == "dragon7") << "\n";
std::cout << (password == "Dragon7") << "\n";
std::cout << (password == "dragon7 ") << "\n";
std::cout << (password != "tiger") << "\n";
```

Output:

    true
    false
    false
    true

"Exactly" means character by character. `D` and `d` are different
characters with different codes, so `"Dragon7"` does not match. A space
at the end is a character too. When a comparison you expect to be true
comes out false, print both strings between `[` and `]`: hidden spaces
become visible.

## Searching and cutting

From `exercises/07/02-search-and-cut.cpp`:

```cpp
std::string email = "budi@example.com";

auto at_sign = email.find('@');
std::string user = email.substr(0, at_sign);
std::string host = email.substr(at_sign + 1);
std::cout << "user: " << user << "\n";
std::cout << "host: " << host << "\n";

std::cout << std::boolalpha;
std::cout << "ends with .com: " << email.ends_with(".com") << "\n";
std::cout << "has a space: " << (email.find(' ') != std::string::npos) << "\n";

email.replace(0, at_sign, "arif");
std::cout << email << "\n";
```

Output:

    user: budi
    host: example.com
    ends with .com: true
    has a space: false
    arif@example.com

- `find` returns the position of the first match. `rfind` returns the
  last one.
- `substr(start, count)` copies a part. Without `count`, it goes to the
  end.
- `replace(start, count, text)` changes the string itself.
- `starts_with` and `ends_with` give a `bool`. They are new in C++20.

Work through it with the positions. In `budi@example.com`, the `@` is at
position 4. `substr(0, 4)` copies 4 characters from position 0: `budi`.
`substr(5)` copies everything from position 5: `example.com`. The `+ 1`
skips the `@` itself. `replace(0, 4, "arif")` removes the 4 characters
of `budi` and puts `arif` in their place. The new text may be longer or
shorter than the part it replaces.

Note that the second number of `substr` and `replace` is a **count**,
not an end position. `substr(2, 3)` means "3 characters starting at
position 2", not "from position 2 to position 3".

When `find` finds nothing, it returns the special value
`std::string::npos`. `!=` means "is not equal to", so
`email.find(' ') != std::string::npos` is true when there is a space.
Check for `npos` before you use a position. Chapter 9 shows how.

### More ways to search

`find` can start searching at a given position, and it can search for a
piece of text as well as a single character. From
`exercises/07/09-find-more.cpp`:

```cpp
std::string path = "home/budi/notes/todo.txt";

std::cout << "first /: " << path.find('/') << "\n";
std::cout << "second /: " << path.find('/', 5) << "\n";
std::cout << "last /: " << path.rfind('/') << "\n";
std::cout << "\"budi\" at: " << path.find("budi") << "\n";
std::cout << "no #: " << path.find('#') << "\n";
std::cout << "npos: " << std::string::npos << "\n";
```

Output:

    first /: 4
    second /: 9
    last /: 15
    "budi" at: 5
    no #: 18446744073709551615
    npos: 18446744073709551615

- `find('/', 5)` starts at position 5, so it skips the `/` at 4 and
  finds the next one at 9.
- `find("budi")` returns the position where the match starts.
- `npos` is the largest number the position type can hold. No string is
  that long, so it can never be a real position.

The position type is `std::size_t`, a whole-number type that cannot be
negative. Chapter 10 says more about it. The examples store positions
with `auto`, so they get this type without writing it. Do not store a
position in an `int`: `npos` does not fit and becomes -1, and comparing
that `int` with `std::string::npos` gives a warning about different
signedness.

*Detail; you can skip this paragraph on a first reading.* An unchecked
`npos` often causes strange results instead of a clear error. `npos +
1` wraps around to 0, so in the email example without an `@`,
`email.substr(at_sign + 1)` would copy the whole string.

### Changing a string in place

From `exercises/07/08-change-text.cpp`:

```cpp
std::string text = "Hello world";

text.insert(5, ",");
std::cout << text << "\n";

text.erase(0, 7);
std::cout << text << "\n";

std::string line(10, '-');
std::cout << line << "\n";

std::cout << std::boolalpha << "empty: " << text.empty() << "\n";
text.clear();
std::cout << "empty: " << text.empty() << ", size " << text.size() << "\n";
```

Output:

    Hello, world
    world
    ----------
    empty: false
    empty: true, size 0

| Function | Does |
|---|---|
| `insert(pos, text)` | puts text in front of position `pos` |
| `erase(pos, count)` | removes `count` characters from `pos` |
| `replace(pos, count, text)` | removes and inserts in one step |
| `std::string(n, c)` | creates a string of `n` copies of the character `c` |
| `empty()` | true when the size is 0 |
| `clear()` | removes everything |

`insert`, `erase`, `replace` and `clear` change the string they are
called on, so a line such as `text.erase(0, 7);` is complete on its
own. `substr` does not change anything: it makes a new string and
leaves the original as it was. `text.substr(0, 5);` on a line of its own
does nothing useful, because the new string is thrown away at once.
Store it, as in `std::string start = text.substr(0, 5);`, or print it.
g++ 15 warns about the line on its own with `ignoring return value`.

`std::string line(10, '-');` writes the starting value a fourth way,
next to the three in Chapter 5: the values in parentheses are handed to
`std::string`, which builds the text from them, here 10 copies of `-`.
Braces do not do the same thing: `std::string line{10, '-'};` makes a
string of only two characters, the one with code 10 and `-`.

## Text and numbers

The text `"42"` and the number `42` are different things. From
`exercises/07/03-numbers-and-text.cpp`:

```cpp
std::string typed = "42";
std::cout << typed + typed << "\n";

int number = std::stoi(typed);
std::cout << number + number << "\n";

double price = std::stod("12.75");
std::cout << price * 2 << "\n";

std::string label = "Level " + std::to_string(number);
std::cout << label << "\n";
```

Output:

    4242
    84
    25.5
    Level 42

`typed + typed` joins two pieces of text, so `"42"` and `"42"` become
`"4242"`. After `std::stoi`, the same `+` adds two numbers. The type
decides what an operator does.

| From | To | Use |
|---|---|---|
| string | `int` | `std::stoi(text)` |
| string | `double` | `std::stod(text)` |
| number | string | `std::to_string(number)` |

`std::stoi("hello")` stops the program with an error. Chapter 27 covers
how to handle that.

### What the conversions accept

`std::stoi` reads as many digits as it can from the start, and ignores
the rest. From `exercises/07/10-stoi-edges.cpp`:

```cpp
std::cout << std::stoi("42abc") << "\n";
std::cout << std::stoi("   7") << "\n";
std::cout << std::stoi("-15") << "\n";
std::cout << std::stoi("3.99") << "\n";
std::cout << std::to_string(3.5) << "\n";
std::cout << std::stoi("abc") << "\n";
std::cout << "not reached\n";
```

Output:

    42
    7
    -15
    3
    3.500000
    terminate called after throwing an instance of 'std::invalid_argument'
      what():  stoi
    Aborted (core dumped)

- `"42abc"` gives 42. The letters are ignored without any message.
- Spaces at the start are skipped, and a minus sign is understood.
- `"3.99"` gives 3. The dot is not a digit, so reading stops there.
- `std::to_string(3.5)` gives `3.500000`, with six decimals. Chapter 8
  shows how to choose the number of decimals.
- `"abc"` has no digits at the start, so there is no number to give.
  The program stops with `invalid_argument`, and `what(): stoi` names
  the function that failed.

So `std::stoi` is lenient with extra text after the number, and strict
when there is no number at all. That matters when the text comes from a
user. Chapter 27 shows a stricter way to convert.

## A note on characters

`size()` really counts **bytes**. The English letters, digits and
common punctuation take one byte each. Letters such as `é` and scripts
such as Japanese take two or more bytes each in UTF-8, the encoding
Linux uses. Printing them works fine, but `size()` is larger than you
expect and `[]` may return a piece of a character. The examples in this
book use plain English letters where that matters.

From `exercises/07/12-utf8.cpp`:

    Cafe: 4
    Café: 5

`Café` has four letters but five bytes, because `é` takes two. The
terminal puts the two bytes back together when it prints them, so the
text looks right. Only code that counts or indexes notices.

### Upper and lower case

`<cctype>` has functions for single characters. `std::toupper(c)` gives
the uppercase version of a letter, and `std::tolower(c)` the lowercase
one. Other English characters, such as digits and punctuation, come
back unchanged. From
`exercises/07/11-chars.cpp`:

```cpp
std::string name = "budi";

name[0] = static_cast<char>(std::toupper(name[0]));
std::cout << name << "\n";

char last = static_cast<char>(std::toupper(name.back()));
std::cout << last << "\n";
std::cout << std::toupper('x') << "\n";
```

Output:

    Budi
    I
    88

For historical reasons these functions take and return an `int`, not a
`char`. That is why the last line prints 88, the code of `X`, and why
the other lines use `static_cast<char>` to turn the result back into a
character. They work on one character at a time. Chapter 10 shows a
loop that visits every position of a string. With `name[i]` in place of
`name[0]`, the same line then changes every character.

These functions only know the English letters. Do not give them a byte
of a character such as `é`: stored in a `char`, those bytes are
negative numbers, and for these functions a negative number, apart
from one special value, is undefined behaviour. For text that may contain such characters, convert
first: `std::toupper(static_cast<unsigned char>(c))`. Then `é` is left
as it is.

::: try-this
In `exercises/07/02-search-and-cut.cpp`, change the email to one with a
longer user name. Does the rest still work? Then remove the `@` and see
what is printed. `find` then returns `npos`, so `substr(0, at_sign)` and
`replace(0, at_sign, "arif")` take everything up to the end. The
*Detail* paragraph about `npos + 1` in "More ways to search" explains
the `host` line.
:::

::: try-this
In `exercises/07/01-strings.cpp`, print `full.size() - 1` and
`full[full.size() - 1]`. Compare them with `full.back()`. Then try
`full.at(full.size())` and read the message.
:::

::: try-this
In `exercises/07/10-stoi-edges.cpp`, add a line with
`std::stoi("99999999999")`, a number too large for an `int`. Put it
before the `"abc"` line. What does the error say this time?
:::

## Homework

::: homework
### Problem 1 — Username

Open `exercises/07/homework/01-username.cpp`. Build a username from the
first letter of the first name, the last name, and the last two digits
of the year: `bsantoso09`.

### Problem 2 — File name

Open `exercises/07/homework/02-file-name.cpp`. Split
`holiday.photo.jpg` into the name `holiday.photo` and the extension
`jpg`.

### Problem 3 — Censor

Open `exercises/07/homework/03-censor.cpp`. Replace the secret word in
the text with the same number of stars.

### Challenge — Swap names

Open `exercises/07/homework/04-swap-names.cpp`. Turn `Tanaka, Keiko`
into `Keiko Tanaka`. It must work for any name written as
`Last, First` (last name, comma, first name).
:::

Stuck or finished? Open the
[homework solutions page](07-strings-solutions.html).
