# Homework 23, challenge -- solution: Word count.
#
# Run with: python exercises/23/homework/solutions/04-word-frequency.py

words = ["apple", "banana", "apple", "cherry", "apple", "banana"]

counts = {}
for word in words:
    if word in counts:
        counts[word] = counts[word] + 1
    else:
        counts[word] = 1

for word, count in counts.items():
    print(word, count)
