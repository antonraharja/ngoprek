# Homework 24, problem 1 -- solution: Shopping line.
#
# Run with: python exercises/24/homework/solutions/01-shopping-line.py

to_buy = ["milk", "eggs", "bread", "apples", "rice"]
bought = ["eggs", "rice"]

still_needed = [item for item in to_buy if item not in bought]
still_needed.sort()
print(", ".join(still_needed))
