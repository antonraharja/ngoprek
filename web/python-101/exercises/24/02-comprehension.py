# Chapter 24 example: list comprehensions and filtering.
#
# Run with: python exercises/24/02-comprehension.py

nums = [1, 2, 3, 4, 5]

doubled = [x * 2 for x in nums]
print(doubled)

evens = [x for x in nums if x % 2 == 0]
print(evens)

scores = [7, 12, 24, 30]
texts = [str(n) for n in scores]
print(texts)
print(" ".join(texts))
