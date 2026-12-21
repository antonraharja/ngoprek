# Chapter 21a example: a function that returns two values as a tuple.
#
# Run with: python exercises/21/02-divmod.py

def divide(a, b):
    return a // b, a % b

q, r = divide(17, 5)
print(q, r)

result = divide(20, 6)
print(result)
print(result[0])
print(result[1])
