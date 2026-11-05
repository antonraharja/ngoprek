# Homework 25, problem 3 -- solution module.

_count = 0

def increment():
    global _count
    _count = _count + 1

def get():
    return _count

def reset():
    global _count
    _count = 0
