# Chapter 22 example: adding and removing items.
#
# Run with: python exercises/22/02-insert-remove.py

fruits = ["apple", "banana"]

fruits.append("cherry")
fruits.append("date")
print(fruits)

fruits.insert(0, "apricot")
print(fruits)

last = fruits.pop()
print("Popped:", last)
print(fruits)

fruits.pop(0)
print(fruits)

fruits.remove("banana")
print(fruits)

del fruits[0]
print(fruits)

if "cherry" in fruits:
    print("cherry is still in the list")
if "banana" not in fruits:
    print("banana is gone")
