# Chapter 21a example: a variable made inside a function starts fresh
# on every call. A variable outside the function keeps its value.
#
# Run with: python exercises/21/03-counter-scope.py

def counter_step():
    count = 0
    count = count + 1
    return count

print(counter_step())
print(counter_step())
print(counter_step())

# A variable OUTSIDE the function keeps its value between calls.
# step() assigns to it, so step() needs the global line.

total = 0

def step():
    global total
    total = total + 1
    return total

print(step())
print(step())
print(step())
