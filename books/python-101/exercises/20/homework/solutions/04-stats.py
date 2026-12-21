# Homework 20, challenge -- solution: Stats of five typed numbers.
#
# Run with: python exercises/20/homework/solutions/04-stats.py

total = 0
negatives = 0
has_zero = False

for _ in range(5):
    n = int(input("Number: "))
    total = total + n
    if n < 0:
        negatives = negatives + 1
    if n == 0:
        has_zero = True

print("total", total)
print("negative", negatives)
print("any zero", has_zero)
