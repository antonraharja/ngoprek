# Homework 14, challenge -- solution: Last letters.
#
# Uses negative indexes to print the end of a word, the word without
# its last letter, and the length.
#
# Run with: python exercises/14/homework/solutions/04-last-letter.py

word = "programming"

print(word[-1])
print(word[-3:].upper())
print(word[:-1])
print(len(word))
