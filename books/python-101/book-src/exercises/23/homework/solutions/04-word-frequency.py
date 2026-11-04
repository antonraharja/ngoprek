# Homework 23, challenge -- solution.

words = ["apple", "banana", "apple", "cherry", "apple", "banana"]

counts = {}
for word in words:
    counts[word] = counts.get(word, 0) + 1

for word, count in counts.items():
    print(word, count)
