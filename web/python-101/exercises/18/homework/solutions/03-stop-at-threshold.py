# Homework 18, problem 3 -- solution: Stop at the threshold.
#
# Run with: python exercises/18/homework/solutions/03-stop-at-threshold.py

i = 1
total = 0

while True:
    total = total + i
    if total > 100:
        break
    i = i + 1

print("Stopped at i =", i, "with total =", total)
