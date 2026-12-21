# 15. Maps and sets — Homework solutions

The solution files are in `exercises/15/homework/solutions/`. Files with
`brackets`, `spaces` or `sort-word` in the name are the mistakes this
page discusses.

## Problem 1 — Dictionary

**How to think about it.** Check, then read.

The map already holds the words, so the work is in the loop: for each
word typed, ask whether it is a key. If it is, read its value with
`at`. If not, print the message. `contains` answers the first question
without changing the map, and `at` reads without changing it.

```cpp
const std::map<std::string, std::string> dictionary = {
    {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

std::string word;
while (std::cin >> word) {
    if (dictionary.contains(word)) {
        std::cout << word << " = " << dictionary.at(word) << "\n";
    } else {
        std::cout << word << " is not in the dictionary\n";
    }
}
```

Each translation appears as soon as you press Enter. Press Ctrl + D on
an empty line to end the input.

Input:

```text
cat
dog
water
```

Output:

    cat
    cat = kucing
    dog
    dog is not in the dictionary
    water
    water = air

The dictionary is `const` here. Then `dictionary[word]` does not even
compile, because it could add an entry. The compiler protects you from
the trap in the chapter. `exercises/15/06-const-map.cpp` there shows
the error message.

Making a variable `const` when it should never change is a habit worth
having. It costs one word, and the compiler then finds a whole group of
mistakes for you.

**Common mistakes.**

- Testing with `[]`. With a `const` map that does not compile, so this
  version leaves the `const` out. It looks reasonable, and the output
  is even correct:

  ```cpp
  std::map<std::string, std::string> dictionary = {
      {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

  std::string word;
  while (std::cin >> word) {
      if (dictionary[word] != "") {
          std::cout << word << " = " << dictionary[word] << "\n";
      } else {
          std::cout << word << " is not in the dictionary\n";
      }
  }
  std::cout << dictionary.size() << " entries now\n";
  ```

  Type the words on one line, then press Ctrl + D on an empty line.

  Input:

  ```text
  cat dog fish water
  ```

  Output:

      cat dog fish water
      cat = kucing
      dog is not in the dictionary
      fish is not in the dictionary
      water = air
      5 entries now

  The map started with three entries and ends with five. `dog` and `fish`
  were added with an empty translation by the test itself. In a small
  program, you would not notice. In a program that runs for a long time,
  the map grows with every unknown word. And the next time someone looks
  up `dog`, the map says it is there, with an empty value.

- Calling `at` without `contains`. The first unknown word stops the
  program with `std::out_of_range`, as `exercises/15/05-at-missing.cpp`
  in the chapter shows.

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

The key type is `char`, a single character. Characters are compared by
their codes, like the strings in the chapter, so the letters come out
in alphabetical order. The value type is `int`, so a new letter starts
at 0.

`std::string(count, '*')` uses the same "count and value" form as
`std::vector<int>(3, 7)` in Chapter 14: `count` copies of `'*'`.

The program reads with `std::getline`, so the whole line, spaces
included, is in `text`. With `std::cin >> text`, only the first word
would be counted.

**Common mistakes.**

- Forgetting to skip the spaces:

  Input:

  ```text
  cat dog fish water
  ```

  Output:

      cat dog fish water
       : ***
      a: **
      c: *
      d: *
      e: *
      f: *
      g: *
      h: *
      i: *
      o: *
      r: *
      s: *
      t: **
      w: *

  The first line of output looks empty, but it is the space: three spaces
  in the input, three stars. The space has a smaller code than every
  letter, so it is sorted first.

- Expecting `A` and `a` to be counted together. They are different
  characters with different codes, and each gets its own entry, with
  all capital letters before all small ones. To count them together,
  turn each letter into a small letter first. `std::tolower` from
  `<cctype>` does that.

## Problem 3 — Common friends

**How to think about it.** Go through one set and ask the other.

```cpp
for (const std::string& name : keiko) {
    if (dewi.contains(name)) {
        std::cout << name << "\n";
    }
}
```

    Budi
    Sari

The loop goes over Keiko's friends in sorted order: Arif, Budi, Sari.
For each, `dewi.contains(name)` asks the other set. Arif is not there,
Budi and Sari are. The output is sorted, because the loop goes over a
sorted set.

It does not matter which set the loop goes over. The common names are
the same either way. When one set is much smaller, loop over the small
one: then there are fewer questions to ask.

**Common mistakes.**

- Two nested loops that compare every pair. It works, but a set can
  answer the question directly and much faster. With a thousand names
  in each set, the nested loops make a million comparisons. The
  solution makes a thousand questions of about ten steps each.
- Removing the names from one set while the loop goes over it, to keep
  only the common ones. That breaks the loop. Print them, or collect
  them in a third set.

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

for (const auto& [key, group] : groups) {
    for (const std::string& word : group) {
        std::cout << word << " ";
    }
    std::cout << "\n";
}
```

    apple
    listen silent
    stone notes onset

`groups[key].push_back(word)` relies on the same behaviour as counting:
a missing key starts with an empty vector.

The map is filled like this:

| Word | Key | Group after |
|---|---|---|
| `listen` | `eilnst` | listen |
| `stone` | `enost` | stone |
| `silent` | `eilnst` | listen silent |
| `notes` | `enost` | stone notes |
| `apple` | `aelpp` | apple |
| `onset` | `enost` | stone notes onset |

The groups are printed in the order of their keys: `aelpp`, `eilnst`,
`enost`. Inside a group, the words keep the order in which they were
added, because the value is a vector.

The key is a means to an end and is not printed. The loop still names
it in `[key, group]`, because a structured binding needs a name for
each part.

**Common mistakes.**

- Sorting `word` itself. It is a `const` reference, so that does not
  compile (message shortened):

      exercises/15/homework/solutions/04-anagrams-sort-word.cpp: In function ‘int main()’:
      exercises/15/homework/solutions/04-anagrams-sort-word.cpp:16:26: error: no match for call to ‘(const std::ranges::__sort_fn) (const std::string&)’
         16 |         std::ranges::sort(word);
            |         ~~~~~~~~~~~~~~~~~^~~~~~

  The message does not say `const` in plain words, but the type in the
  brackets does: `const std::string&`. `sort` needs a string it may
  change. Sort a copy, as the solution does with `std::string key =
  word;`. Even without `const`, sorting `word` would be wrong, because
  then the original words would be lost and the program would print
  `eilnst` instead of `listen`.

- Using a `std::set` as the value. The words would then be sorted
  inside each group, and a word that appears twice in the input would
  appear once. Either can be what you want, but it is a different
  answer.
