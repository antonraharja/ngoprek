# Chapter 21 example: functions that call other functions, and
# keyword arguments.
#
# Run with: python exercises/21/05-calling-functions.py

def square(n):
    return n * n

def sum_of_squares(a, b):
    return square(a) + square(b)

def describe(name, level, hp=100):
    print(f"{name}: level {level}, {hp} HP")

print(sum_of_squares(3, 4))

describe("Keiko", 7)
describe(name="Budi", level=3, hp=40)
describe(level=12, name="Sari")
