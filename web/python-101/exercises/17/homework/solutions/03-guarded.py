# Homework 17, problem 3 -- solution: Guarded division.
#
# Run with: python exercises/17/homework/solutions/03-guarded.py

total = 90
count = 0

if count > 0 and total / count > 20:
    print("Average: " + str(total / count))
else:
    print("no data")
