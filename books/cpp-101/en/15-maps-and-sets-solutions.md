# 15. Maps and sets — Homework solutions

The solution files are in `exercises/15/homework/solutions/`.

## Problem 1 — Dictionary

**How to think about it.** Check, then read.

```cpp
std::string word;
while (std::cin >> word) {
    if (dictionary.contains(word)) {
        std::cout << word << " = " << dictionary.at(word) << "\n";
    } else {
        std::cout << word << " is not in the dictionary\n";
    }
}
```

    cat
    cat = kucing
    dog
    dog is not in the dictionary
    water
    water = air

The dictionary is `const` here. Then `dictionary[word]` does not even
compile, because it could add an entry. The compiler protects you from
the trap in the chapter.

## Problem 2 — Letter count

**How to think about it.** The same as counting words, with `char` as
the key. `std::string(count, '*')` creates the stars.

```cpp
std::map<char, int> counts;
for (char letter : text) {
    if (letter != ' ') {
        ++counts[letter];
    }
}
for (const auto& [letter, count] : counts) {
    std::cout << letter << ": " << std::string(count, '*') << "\n";
}
```

## Problem 3 — Common friends

**How to think about it.** Go through one set and ask the other.

```cpp
for (const std::string& name : keiko) {
    if (dewi.contains(name)) {
        std::cout << name << "\n";
    }
}
```

**Common mistakes.**

- Two nested loops that compare every pair. It works, but a set can
  answer the question directly and much faster.

## Challenge — Anagrams

**How to think about it.** Find a key that is the same for all words of
a group. The sorted letters are such a key: `listen` and `silent` both
become `eilnst`. The value is then a vector with all words of that
group.

```cpp
std::map<std::string, std::vector<std::string>> groups;
for (const std::string& word : words) {
    std::string key = word;
    std::ranges::sort(key);
    groups[key].push_back(word);
}
```

    apple
    listen silent
    stone notes onset

`groups[key].push_back(word)` relies on the same behaviour as counting:
a missing key starts with an empty vector.

**Common mistakes.**

- Sorting `word` itself. It is a `const` reference, so that does not
  compile. Sort a copy.
