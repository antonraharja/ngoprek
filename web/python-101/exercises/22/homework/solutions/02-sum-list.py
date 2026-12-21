# Homework 22a, problem 1 -- solution: Sum the list.
#
# Run with: python exercises/22/homework/solutions/02-sum-list.py

scores = [12, 7, 24, 9, 30]

total = 0
for value in scores:
    total = total + value

print(f"Total: {total}")
print(f"Check: {sum(scores)}")
print(f"Lowest: {min(scores)}")
print(f"Highest: {max(scores)}")
