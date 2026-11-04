# Homework 24 solution, problem 2: high to low.
# Run with: python exercises/24/homework/solutions/02-high-to-low.py

nums = [30, 12, 7, 24]
nums.sort(reverse=True)
print(" ".join(str(n) for n in nums))
