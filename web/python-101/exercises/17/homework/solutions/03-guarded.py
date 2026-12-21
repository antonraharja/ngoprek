# Homework 17, problem 3 -- solution: Guarded first letter.
#
# Run with: python exercises/17/homework/solutions/03-guarded.py

name = ""

if name != "" and name[0].isupper():
    print("Capital first letter")
else:
    print("No capital first letter")
