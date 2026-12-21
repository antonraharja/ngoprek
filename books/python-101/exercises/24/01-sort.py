# Chapter 24 example: sorting with .sort() and sorted().
#
# Run with: python exercises/24/01-sort.py

numbers = [30, 12, 7, 24]

ordered = sorted(numbers)
print(ordered)
print(numbers)

numbers.sort()
print(numbers)

numbers.sort(reverse=True)
print(numbers)

words = ["banana", "fig", "apple", "kiwi"]
print(sorted(words))
print(sorted(words, key=len))

names = ["banana", "Cherry", "apple"]
print(sorted(names))
print(sorted(names, key=str.lower))
