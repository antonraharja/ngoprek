# Chapter 20 example: accumulate the sum of 1 to 20.
# Add the count pattern below it to print how many of those numbers
# divide evenly by 3.
#
# Run with: python exercises/20/01-patterns.py

total = 0
for i in range(1, 21):
    total = total + i
print("total", total)
