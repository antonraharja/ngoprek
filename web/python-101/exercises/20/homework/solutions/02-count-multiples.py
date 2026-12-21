# Homework 20, problem 2 -- solution: Count multiples.
#
# Run with: python exercises/20/homework/solutions/02-count-multiples.py

hits = 0
for i in range(1, 51):
    if i % 7 == 0:
        hits = hits + 1
print(hits)
