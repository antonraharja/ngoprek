# 15. Maps and sets

A vector finds things by position. Often you want to find them by name
instead: the phone number of Keiko, the price of noodles. That is a
**map**.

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

::: warn
Reading a missing key with `phones["Sari"]` does not fail. It **adds**
Sari with an empty value. For reading, use `contains` and `at`.
:::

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

    the cat and the dog and the bird
    and 2
    bird 1
    cat 1
    dog 1
    the 3

`++counts[word]` creates the entry with 0 if needed, then adds 1.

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

## Which container?

| You want to | Use |
|---|---|
| keep things in order of adding, or by position | `std::vector` |
| look up a value by a key | `std::map` |
| know whether something is present, without duplicates | `std::set` |

There are also `std::unordered_map` and `std::unordered_set`. They are
used in the same way and are usually faster with many entries, but the
order of the loop is unpredictable. Start with `std::map`.

When you are not sure, start with a vector.

::: try-this
In `exercises/15/01-map.cpp`, print `phones["Sari"]` and then the size.
How many entries are there now?
:::

## Homework

::: homework
### Problem 1 — Dictionary

Open `exercises/15/homework/01-dictionary.cpp`. Read words until the
input ends and print the translation of each, or say that the word is
not in the dictionary.

### Problem 2 — Letter count

Open `exercises/15/homework/02-letter-count.cpp`. Count each letter in a
line, without the spaces, and print one star for each:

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
of a string.
:::

Stuck or finished? Open the
[homework solutions page](15-maps-and-sets-solutions.html).
