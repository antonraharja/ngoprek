# Chapter 22 example: creating and looping a list.

fruits = ["apple", "banana", "cherry"]

print(fruits[0])
print(fruits[1])
print(fruits[2])
print("Length:", len(fruits))

for i, v in enumerate(fruits, 1):
    print(i, v)

# Try-this: add a fourth fruit and watch the length grow.
