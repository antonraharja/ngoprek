# 29. Dynamic memory — Homework solutions

The `.c` solution files are in `exercises/29/homework/solutions/`.

## Problem 1 — Reversed copy

**Problem.** Return a new heap array with the numbers in reverse order.

**How to think about it.** Three steps: take a block for `count`
numbers, fill it, return it. Element `i` of the copy comes from the
other end of the original, `count - 1 - i`, the partner index of
`reverse` in Chapter 23. The original is only read, so it is a
`const int *`. The caller owns the result.

**Worked solution.**

```c
// Homework 29, problem 1 -- solution.
//
// The copy is filled from the other end: element i of the copy is
// element count - 1 - i of the original. The function only reads the
// original, so it takes a const int *. The caller owns the copy.

#include <stdio.h>
#include <stdlib.h>

void print_values(const char *label, const int *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}

// Returns a new array, or NULL. The caller must free it.
int *reversed_copy(const int *values, size_t count) {
    int *copy = malloc(count * sizeof *copy);
    if (copy == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        copy[i] = values[count - 1 - i];
    }
    return copy;
}

int main(void) {
    int digits[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    size_t count = sizeof(digits) / sizeof(digits[0]);

    print_values("Original", digits, count);

    int *reversed = reversed_copy(digits, count);
    if (reversed == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    print_values("Reversed", reversed, count);
    free(reversed);
    return 0;
}
```

    Original: 3 1 4 1 5 9 2 6
    Reversed: 6 2 9 5 1 4 1 3

`print_values` takes `const char *label` for its text, so one function
prints both lines.

**Common mistakes.**

- `malloc(count)`. That is `count` bytes, room for only 2 of the 8
  `int`s; the loop writes past the end of the block.
- A local array `int copy[8];` returned from the function. GCC warns
  `function returns address of local variable`.
- Forgetting `free(reversed);`. The output is the same; the block
  leaks.

## Problem 2 — Join with the exact size

**Problem.** Join words with a separator into a new string of exactly
the right size.

**How to think about it.** Count before copying. The result holds every
word, one separator between each pair, and the `'\0'`. With `count`
words there are `count - 1` separators, but only when `count` is at
least 1: for a `size_t`, `0 - 1` is the largest possible value. Then
copy with a pointer `end` that always points to where the next piece
goes.

**Worked solution.**

```c
// Homework 29, problem 2 -- solution.
//
// The size is the length of every word, plus one separator between each
// pair (count - 1 of them), plus 1 for the '\0'. With count 0 there is
// no separator, so the subtraction is skipped. The words are then copied
// with memcpy at a moving position, end.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string, or NULL. The caller must free it.
char *join(const char *words[], size_t count, const char *separator) {
    size_t separator_length = strlen(separator);
    size_t size = 1;
    for (size_t i = 0; i < count; i++) {
        size += strlen(words[i]);
    }
    if (count > 0) {
        size += (count - 1) * separator_length;
    }

    char *result = malloc(size);
    if (result == NULL) {
        return NULL;
    }

    char *end = result;
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            memcpy(end, separator, separator_length);
            end += separator_length;
        }
        size_t length = strlen(words[i]);
        memcpy(end, words[i], length);
        end += length;
    }
    *end = '\0';
    return result;
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors"};
    size_t counts[3] = {3, 1, 0};

    for (size_t i = 0; i < 3; i++) {
        char *line = join(moves, counts[i], ", ");
        if (line == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("[%s] (%zu characters)\n", line, strlen(line));
        free(line);
    }
    return 0;
}
```

    [rock, paper, scissors] (21 characters)
    [rock] (4 characters)
    [] (0 characters)

For three moves the size is 4 + 5 + 8 letters, 2 separators of 2, and
the `'\0'`: 22 bytes, of which `strlen` counts 21. With no words the
block is 1 byte, just the `'\0'`, which is still a valid empty string
that can be printed and freed.

Building with `snprintf(end, size - (end - result), ...)` also works;
with the size computed in advance, `memcpy` cannot go past the end.

**Common mistakes.**

- Leaving out the `+ 1` for the `'\0'` (`size_t size = 0;`). The last
  byte is written one past the block: a buffer overrun, which may not
  show in a test.
- `(count - 1) * separator_length` without the `count > 0` check. With
  `count` 0 the size wraps around and `malloc` gets a huge number.
- Putting the separator after every word. The result ends in `, `.

## Problem 3 — Numbers above the average

**Problem.** Read numbers until the end of input into a growing list,
then print the numbers above the average.

**How to think about it.** The average is only known after the last
number, so every number must be kept until then. That is the list of
`exercises/29/03-grow.c` with a different start: empty, so the first
number grows it to 2. The rest is Chapter 23's average and a second
loop over the list.

**Worked solution.**

```c
// Homework 29, problem 3 -- solution.
//
// The list starts empty (NULL, count 0, capacity 0). realloc(NULL, size)
// works like malloc, so the first number needs no special case: the
// capacity goes 0 -> 2 -> 4 -> 8. The average needs every number, which
// is why they are kept, and why the list must be able to grow.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 2;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(numbers);
                return 1;
            }
            numbers = bigger;
            capacity = new_capacity;
        }
        numbers[count] = value;
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }

    long long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += numbers[i];
    }
    double average = (double) total / count;

    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Average: %.1f\n", average);
    printf("Above average:");
    for (size_t i = 0; i < count; i++) {
        if (numbers[i] > average) {
            printf(" %d", numbers[i]);
        }
    }
    printf("\n");

    free(numbers);
    return 0;
}
```

    12
    7
    x
    Skipped.
    30
    18
    3
    5 numbers, capacity 8
    Average: 14.0
    Above average: 30 18

With no numbers, the program prints `No numbers.` and returns before
dividing by zero; `numbers` is still `NULL` then, so there is nothing to
free. `total` is a `long long`, so many large numbers do not overflow
an `int`.

**Common mistakes.**

- `numbers = realloc(numbers, ...)`. Works in every test, and loses the
  list in the one case it is meant for.
- `realloc(numbers, new_capacity)`, without `* sizeof *numbers`. The
  block gets bytes, not `int`s, and the list writes past its end from
  the third number on.
- Growing after storing: `numbers[count] = value;` when `count` equals
  `capacity` writes one element past the block.

## Problem 4 — Fix the memory mistakes

**Problem.** Find and fix four mistakes with heap memory.

**How to think about it.** Compile first. GCC reports one mistake:

    exercises/29/homework/04-fix-memory.c: In function 'main':
    exercises/29/homework/04-fix-memory.c:55:5: warning: pointer 'scores' used after 'free' [-Wuse-after-free]
       55 |     printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/29/homework/04-fix-memory.c:54:5: note: call to 'free' here
       54 |     free(scores);
          |     ^~~~~~~~~~~~

(It repeats the warning for each of the other three `scores[...]`.) Run
anyway, the scores line prints numbers that were never stored, such as
`Scores: 1091437246 6 1103014482 73411862`, different from run to run.

For the other three, follow each block from its `malloc` to its
`free` and ask the questions from this chapter: is the result checked?
Is every block freed? Is it used after `free`? Does `realloc` write
straight into the only pointer?

**Worked solution.**

```c
// Homework 29, problem 4 -- solution.
//
// 1. make_greeting checks malloc's result and passes NULL on.
// 2. Each greeting is freed after it is printed; before, every round of
//    the loop lost the block from the round before.
// 3. realloc's result goes into a temporary pointer. When it fails, the
//    old block is still in scores and is freed.
// 4. free comes after the last use of scores, not before it.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new greeting, or NULL. The caller must free it.
char *make_greeting(const char *name) {
    size_t size = strlen("Hello, !") + strlen(name) + 1;
    char *text = malloc(size);
    if (text == NULL) {
        return NULL;
    }
    snprintf(text, size, "Hello, %s!", name);
    return text;
}

int main(void) {
    const char *names[2] = {"Keiko", "Budi"};

    for (size_t i = 0; i < 2; i++) {
        char *greeting = make_greeting(names[i]);
        if (greeting == NULL) {
            return 1;
        }
        puts(greeting);
        free(greeting);
    }

    int *scores = malloc(2 * sizeof *scores);
    if (scores == NULL) {
        return 1;
    }
    scores[0] = 70;
    scores[1] = 85;

    int *bigger = realloc(scores, 4 * sizeof *scores);
    if (bigger == NULL) {
        free(scores);
        return 1;
    }
    scores = bigger;
    scores[2] = 90;
    scores[3] = 95;

    printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    free(scores);
    return 0;
}
```

    Hello, Keiko!
    Hello, Budi!
    Scores: 70 85 90 95

The four fixes:

1. **Unchecked `malloc`** in `make_greeting`: `snprintf` into `NULL`
   would crash. The function now returns `NULL`, which `main` already
   checks.
2. **Leak**: each round of the loop took a new greeting and dropped the
   pointer at the end of the round. `free(greeting);` after `puts`.
3. **Use after free**: `free(scores);` moves after the `printf`.
4. **`realloc` into the only pointer**: on failure the first block
   would be lost. The result goes into `bigger`, and on failure the old
   block is freed before returning.

**Common mistakes.**

- Fixing only the warning. Mistakes 1, 2 and 4 change nothing in a
  normal run, which is exactly why they are dangerous.
- Freeing `greeting` before `puts`. That is a new use after free.
- Writing `if (bigger == NULL) { return 1; }` without `free(scores);`.
  The program ends anyway here, but in a function that returns to its
  caller this is a leak.

## Challenge — Lines in reverse

**Problem.** Keep every line, of any length, and print them in reverse.

**How to think about it.** Two layers of memory. Each line is a block
from `read_line`. The list of lines is a growable array whose elements
are `char *`: the same growth code as for `int`, with
`char **lines` and `sizeof *lines`, the size of one pointer. The list
owns every line in it. Freeing goes from the inside out: the lines
first, then the array that holds their addresses.

**Worked solution.**

```c
// Homework 29, challenge -- solution.
//
// lines is a growable array whose elements are pointers, so one element
// is sizeof *lines (the size of a char *) and the realloc pattern is the
// same as for int. Each line is its own block from read_line, so freeing
// takes two steps: every line first, then the array of pointers. Freeing
// lines first would lose the addresses of the lines.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    char **lines = NULL;
    size_t count = 0;
    size_t capacity = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof *lines);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(line);
                break;
            }
            lines = bigger;
            capacity = new_capacity;
        }
        lines[count] = line;
        count++;
    }

    for (size_t i = count; i > 0; i--) {
        printf("%zu: %s\n", i, lines[i - 1]);
    }

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
```

    one
    two
    three
    3: three
    2: two
    1: one

The input lines are shown as typed, before Ctrl+D. The printing loop
counts down with a `size_t` from `count` to 1 and reads `i - 1`, the
shape from Chapter 23. When `realloc` fails, the line just read is not
in the list yet, so it is freed on its own; the lines already stored
are still printed and freed.

**Common mistakes.**

- `free(lines);` alone. Every line leaks.
- `free(lines);` before the loop over `lines[i]`. The loop then reads
  the freed array: a use after free.
- `sizeof *lines` written as `sizeof **lines`. That is the size of one
  `char`, 1 byte, and the array gets room for only one pointer per 8
  slots it thinks it has.
- Storing a `fgets` buffer instead of `read_line`'s result. Every
  element points to the same array, and all lines print as the last one.

## Done?

You can now take memory while the program runs with `malloc` and
`calloc`, grow it with `realloc`, give it back with `free`, return it
from functions with a clear owner, and read input of any length. The
next chapter, **Finding memory bugs**, uses AddressSanitizer to find
the leaks, overruns and uses after free that this chapter could only
name.
