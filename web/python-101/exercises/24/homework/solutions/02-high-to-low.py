# Homework 24, problem 2 -- solution: High to low.
#
# Run with: python exercises/24/homework/solutions/02-high-to-low.py

nums = [30, 12, 7, 24]

high_to_low = sorted(nums, reverse=True)
print(" ".join([str(n) for n in high_to_low]))
print(nums)
