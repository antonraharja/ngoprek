# Chapter 14 example: an index past the end of a string.
#
# "dragon" has positions 0 to 5. This file crashes on purpose with an
# IndexError on line 9.
#
# Run with: python exercises/14/02-index-error.py

word = "dragon"
print(word[6])
