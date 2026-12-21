# Chapter 22 example: creating a list, reading items, and looping.
#
# Run with: python exercises/22/01-list-loop.py

fruits = ["apple", "banana", "cherry"]

print(fruits)
print(fruits[0])
print(fruits[-1])
print("Length:", len(fruits))

fruits[1] = "blueberry"
print(fruits)

for fruit in fruits:
    print(fruit)

for number, fruit in enumerate(fruits, 1):
    print(f"{number}. {fruit}")
