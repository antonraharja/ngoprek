# Homework 25, problem 3 -- solution: the counter module.
#
# Run with: python exercises/25/homework/solutions/03-counter/main.py

_count = 0

def increment():
    global _count
    _count = _count + 1

def get():
    return _count

def reset():
    global _count
    _count = 0
