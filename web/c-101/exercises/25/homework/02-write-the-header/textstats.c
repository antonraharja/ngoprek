// Homework 25, problem 2: the textstats module. This file is finished;
// write the header textstats.h.

#include <ctype.h>
#include <string.h>

#include "textstats.h"

int count_vowels(const char text[]) {
    int vowels = 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        char c = tolower(text[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            vowels++;
        }
    }
    return vowels;
}

int count_words(const char text[]) {
    int words = 0;
    bool in_word = false;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            words++;
        }
    }
    return words;
}

// Letters only, upper and lower case counted as the same letter.
bool is_palindrome(const char text[]) {
    size_t left = 0;
    size_t right = strlen(text);

    while (left < right) {
        if (!isalpha(text[left])) {
            left++;
        } else if (!isalpha(text[right - 1])) {
            right--;
        } else if (tolower(text[left]) != tolower(text[right - 1])) {
            return false;
        } else {
            left++;
            right--;
        }
    }
    return true;
}
