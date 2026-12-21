# Homework 18, challenge -- solution: Sum 1..N.
#
# Run with: python exercises/18/homework/solutions/04-sum-1-to-n.py

n = int(input("Enter a positive whole number n: "))

total = 0
for i in range(1, n + 1):
    total = total + i

print(f"Sum from 1 to {n} is {total}")
print(f"Formula gives {n * (n + 1) // 2}")
