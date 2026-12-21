# Chapter 22a example: assigning a list does not copy it, and a
# function that changes a list argument changes the caller's list.
#
# Run with: python exercises/22/03-reference.py

a = [1, 2, 3]
b = a
b[0] = 99
print(a)

c = a.copy()
c[0] = 0
print(a)
print(c)

def add_bonus(scores):
    scores.append(100)

my_scores = [10, 20]
add_bonus(my_scores)
print(my_scores)
