# 15. Maps and sets

A vector finds things by position. Often you want to find them by name
instead: the phone number of Keiko, the price of noodles. That is a
**map**.

With a vector of names and a second vector of numbers, you could search
the first for "Keiko" and then read the same position in the second.
That works, but you have to write the search every time and keep both
vectors in step. The search also gets slower as the lists grow. A map
does all of that for you.

## std::map

```cpp
std::map<std::string, std::string> phones = {
    {"Keiko", "0812-555-010"},
    {"Arif", "0812-555-020"},
};
phones["Budi"] = "0812-555-030";
phones["Arif"] = "0812-555-099";

for (const auto& [name, number] : phones) {
    std::cout << name << ": " << number << "\n";
}

if (phones.contains("Sari")) {
    std::cout << phones.at("Sari") << "\n";
} else {
    std::cout << "no number for Sari\n";
}

phones.erase("Budi");
std::cout << phones.size() << " entries\n";
```

    Arif: 0812-555-099
    Budi: 0812-555-030
    Keiko: 0812-555-010
    no number for Sari
    2 entries

`std::map<std::string, std::string>` connects a **key** to a **value**.
The first type is the key, the second the value. Each key appears once.

- `phones["Budi"] = ...` adds an entry, or changes it if the key exists.
- `phones.contains(key)` tells whether the key is there (C++20).
- `phones.at(key)` reads a value and stops the program if the key is
  missing.
- `phones.erase(key)` removes an entry.

The loop visits the entries **sorted by key**. `[name, number]` takes
each entry apart into two names. This is called a **structured
binding**.

Look at Arif in the output. The map was created with one number for
him, and then `phones["Arif"] = "0812-555-099";` gave him another. A key
cannot appear twice, so the second assignment replaced the first value.
The map has three entries, not four. A real phone book where one person
has several numbers needs a vector as the value. That comes later in
this chapter.

### What a map does inside

A map keeps its entries sorted by key, all the time. Each new entry is
put in its place at once. To find a key, the map does not compare it
with every entry. It works like looking up a word in a paper
dictionary: open in the middle, decide whether the word comes before or
after, and repeat with that half. With a thousand entries, that takes
about ten steps. With a million, about twenty.

The keys must be comparable with `<`, so that the map can sort them.
Numbers and strings are. Numbers sort by value, and strings sort
character by character:

```cpp
std::map<int, std::string> finish = {{3, "Budi"}, {1, "Keiko"}, {10, "Sari"}, {2, "Arif"}};
for (const auto& [place, name] : finish) {
    std::cout << place << ". " << name << "\n";
}

std::map<std::string, int> codes = {{"10", 1}, {"9", 2}, {"apple", 3}, {"Zebra", 4}, {"banana", 5}};
for (const auto& [text, value] : codes) {
    std::cout << text << " ";
}
std::cout << "\n";
```

    1. Keiko
    2. Arif
    3. Budi
    10. Sari
    10 9 Zebra apple banana

The `int` keys come out as 1, 2, 3, 10, in the order of their values.
The string keys come out in a different order: `"10"` before `"9"`,
because the character `1` comes before `9`, and `Zebra` before `apple`,
because all capital letters come before all small letters. Strings are
compared by the codes of their characters, not as a dictionary would.
If you want to sort numbers, store them as numbers.

### Reading a key that is not there

::: warn
Reading a missing key with `phones["Sari"]` does not fail. It **adds**
Sari with an empty value. For reading, use `contains` and `at`.
:::

```cpp
std::map<std::string, int> stock = {{"rice", 12}, {"tea", 4}};
std::cout << "size " << stock.size() << "\n";

std::cout << "coffee: " << stock["coffee"] << "\n";
std::cout << "size " << stock.size() << "\n";

for (const auto& [item, count] : stock) {
    std::cout << item << " " << count << "\n";
}
```

    size 2
    coffee: 0
    size 3
    coffee 0
    rice 12
    tea 4

The program only wanted to *look at* the coffee stock. Afterwards, the
map has a third entry with the value 0. `[]` must give back a value it
can return, so when the key is missing, it creates one with the
starting value of the type: 0 for numbers, an empty string for strings,
an empty vector for vectors. If such reads happen in a loop over user
input, the map slowly fills with entries nobody added on purpose.

`at` does not add anything. When the key is missing, it stops the
program:

```cpp
std::cout << "tea: " << stock.at("tea") << "\n";
std::cout << "coffee: " << stock.at("coffee") << "\n";
```

    tea: 4
    terminate called after throwing an instance of 'std::out_of_range'
      what():  map::at
    Aborted (core dumped)

The message has the same form as for a vector in Chapter 14. Chapter 27
shows how to catch it. Usually you avoid it with `contains` before
`at`, as `exercises/15/01-map.cpp` does.

On a `const` map, `[]` is not available at all, because it might change
the map. The first lines of the message (shortened):

    exercises/15/06-const-map.cpp: In function ‘int main()’:
    exercises/15/06-const-map.cpp:13:29: error: passing ‘const std::map<std::__cxx11::basic_string<char>, int>’ as ‘this’ argument discards qualifiers [-fpermissive]
       13 |     std::cout << stock["tea"] << "\n";
          |                             ^

"Discards qualifiers" means: the code wants to call something that may
change the map on a map that is `const`. The `this` argument is the map
that `[]` is used on, here `stock`; Chapter 18 shows where the name
comes from. A map you pass to a function as `const std::map<...>&` is
protected in the same way. That is a good reason to pass maps by `const`
reference when the function only reads.

## Counting with a map

Here that behaviour is useful. A missing `int` value starts at 0, so one
line counts everything:

```cpp
std::map<std::string, int> counts;
std::string word;
while (std::cin >> word) {
    ++counts[word];
}
for (const auto& [text, count] : counts) {
    std::cout << text << " " << count << "\n";
}
```

Type the line, then press Ctrl + D on an empty line.

Input:

```text
the cat and the dog and the bird
```

Output:

    the cat and the dog and the bird
    and 2
    bird 1
    cat 1
    dog 1
    the 3

`++counts[word]` creates the entry with 0 if needed, then adds 1.

The map changes like this while the words come in:

| Word | New entry? | `counts` after |
|---|---|---|
| `the` | yes | the 1 |
| `cat` | yes | cat 1, the 1 |
| `and` | yes | and 1, cat 1, the 1 |
| `the` | no | and 1, cat 1, the 2 |
| `dog` | yes | and 1, cat 1, dog 1, the 2 |

and so on. The entries are always sorted, so the output is in
alphabetical order without any extra work.

Without the map, you would need a vector of words and a vector of
counts, and for each word a search through the first vector. The map
replaces about fifteen lines with one.

## Pairs and structured bindings

Each entry of a map is a `std::pair`: two values of possibly different
types, called `first` and `second`. For a map, `first` is the key and
`second` the value. A pair is also useful on its own, for example to
return two values from a function:

```cpp
std::pair<int, int> min_and_max(int a, int b, int c) {
    int low = a;
    int high = a;
    for (int n : {b, c}) {
        if (n < low) {
            low = n;
        }
        if (n > high) {
            high = n;
        }
    }
    return {low, high};
}

int main() {
    std::pair<std::string, int> entry = {"Keiko", 88};
    std::cout << entry.first << " scored " << entry.second << "\n";

    auto [low, high] = min_and_max(7, 2, 9);
    std::cout << "low " << low << ", high " << high << "\n";
    return 0;
}
```

    Keiko scored 88
    low 2, high 9

`for (int n : {b, c})` runs once for each value in the braces, as in
Chapter 12. `return {low, high};` builds the pair from the two values.
`auto [low, high] = ...` is a structured binding again: it creates two
variables from the two parts of the pair. It is the same syntax as in
the loop over a map, where `const auto& [name, number]` takes each
entry apart.

In the loop, `const auto&` matters for the same reason as in Chapter
14: without the `&`, each entry would be copied. The `auto` is needed
here; structured bindings always use `auto`.

## Maps with vectors as values

The value of a map can be any type, also a vector. Then each key
belongs to a whole list:

```cpp
std::map<std::string, std::vector<std::string>> by_class;
by_class["10A"].push_back("Keiko");
by_class["10B"].push_back("Arif");
by_class["10A"].push_back("Budi");

for (const auto& [name, students] : by_class) {
    std::cout << name << ":";
    for (const std::string& student : students) {
        std::cout << " " << student;
    }
    std::cout << "\n";
}
```

    10A: Keiko Budi
    10B: Arif

`by_class["10A"]` creates an empty vector for `10A` the first time, and
`push_back` adds to it. The second time, the vector exists already, and
Budi is added after Keiko. This is the same rule as for counting, with
an empty vector as the starting value instead of 0.

## std::set

A set is a map with only keys. It answers one question: is this value in
there?

```cpp
std::set<std::string> seen;
for (const std::string name : {"Keiko", "Arif", "Keiko", "Budi"}) {
    bool is_new = seen.insert(name).second;
    std::cout << name << (is_new ? " joined" : " is already here") << "\n";
}
std::cout << seen.size() << " people\n";
```

    Keiko joined
    Arif joined
    Keiko is already here
    Budi joined
    3 people

`insert` returns two values in a `std::pair`, with members `first` and
`second`. `second` is `true` if the value was new.

The braces in the loop hold quoted texts, not `std::string`s. In each
round, a new `std::string` is made from the text for `name`, so there
is nothing to save with a `&` here. For a vector of strings, use
`const std::string&` as in Chapter 14.

A set is also sorted, and it never holds a value twice. Building a set
from a vector removes the duplicates and sorts in one step:

```cpp
std::vector<int> rolls = {4, 2, 6, 2, 4, 4, 1};
std::set<int> faces(rolls.begin(), rolls.end());

for (int face : faces) {
    std::cout << face << " ";
}
std::cout << "\n";

std::cout << std::boolalpha;
std::cout << "rolled a 6: " << faces.contains(6) << "\n";
std::cout << "rolled a 3: " << faces.contains(3) << "\n";
faces.erase(6);
std::cout << faces.size() << " different faces left\n";
```

    1 2 4 6
    rolled a 6: true
    rolled a 3: false
    3 different faces left

`std::set<int> faces(rolls.begin(), rolls.end());` creates the set from
all elements of the vector. `rolls.begin()` marks the first element and
`rolls.end()` the place after the last; Chapter 16 explains these
markers, called iterators. Seven rolls give four different faces.
`contains`, `erase` and `size` work as for a map, with a value in place
of a key.

The order of the original vector is lost. If you need to keep the
values in the order of their first appearance, as in the "No
duplicates" problem of Chapter 14, use a set only to remember what was
seen, and a vector for the result.

## Which container?

| You want to | Use |
|---|---|
| keep things in order of adding, or by position | `std::vector` |
| look up a value by a key | `std::map` |
| know whether something is present, without duplicates | `std::set` |

There are also `std::unordered_map` and `std::unordered_set`. They are
used in the same way and are usually faster with many entries, but the
order of the loop is unpredictable. Of the two kinds of map, start with
`std::map`.

```cpp
std::map<std::string, int> sorted;
std::unordered_map<std::string, int> unsorted;
for (const std::string fruit : {"pear", "apple", "mango", "kiwi", "banana"}) {
    sorted[fruit] = static_cast<int>(fruit.size());
    unsorted[fruit] = static_cast<int>(fruit.size());
}

for (const auto& [fruit, length] : sorted) {
    std::cout << fruit << " ";
}
std::cout << "\n";
for (const auto& [fruit, length] : unsorted) {
    std::cout << fruit << " ";
}
std::cout << "\n";
```

    apple banana kiwi mango pear
    banana kiwi mango apple pear

The first line is sorted. The second line has an order that depends on
how the library stores the entries inside. It may differ between
compilers, and it may change when you add one more fruit. A program
must not rely on it.

When you are not sure which container you need, start with a vector.

| | `std::vector` | `std::map` | `std::set` |
|---|---|---|---|
| Find by | position | key | value |
| Order | as added | sorted by key | sorted |
| Duplicates | allowed | one per key | none |
| `[]` with a missing entry | undefined behaviour | adds it | not available |

::: try-this
In `exercises/15/01-map.cpp`, print `phones["Sari"]` and then the size.
How many entries are there now?
:::

::: try-this
In `exercises/15/02-count-words.cpp`, type `The the THE` as input. How
many entries does the map get, and why? Then change the program so
that it prints only the words that appear more than once.
:::

## Homework

::: homework
### Problem 1 — Dictionary

Open `exercises/15/homework/01-dictionary.cpp`. Read words until the
input ends and print the translation of each, or say that the word is
not in the dictionary.

### Problem 2 — Letter count

Open `exercises/15/homework/02-letter-count.cpp`. Count each letter in a
line, without the spaces, and print one star for each.

Input:

```text
banana bread
```

Output:

    banana bread
    a: ****
    b: **
    d: *
    e: *
    n: **
    r: *

### Problem 3 — Common friends

Open `exercises/15/homework/03-common-friends.cpp`. Print the names that
are in both sets.

### Challenge — Anagrams

Open `exercises/15/homework/04-anagrams.cpp`. Anagrams are words made of
the same letters, such as `listen` and `silent`. Print each group on its
own line. Hint: the letters of two anagrams are equal once they are
sorted. `std::ranges::sort(text)` from `<algorithm>` sorts the letters
of a string `text`; the starter file already includes `<algorithm>`.
Chapter 16 explains sorting, but this one call is all you need here.
:::

Stuck or finished? Open the
[homework solutions page](15-maps-and-sets-solutions.html).
