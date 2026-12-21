# Homework 24, challenge -- solution: Top three.
#
# Run with: python exercises/24/homework/solutions/04-top-three.py

scores = [30, -5, 12, 45, 7, -1, 24, 50]

valid = [s for s in scores if s >= 0]
valid.sort(reverse=True)

top = valid[:3]
print(" ".join([str(s) for s in top]))
