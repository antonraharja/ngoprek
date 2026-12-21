# Chapter 24 example: removing items while looping skips items.
# Building a new list is the safe way.
#
# Run with: python exercises/24/03-remove-dead.py

# The wrong way: removing from the list the loop is walking through.
hp = [30, 0, 0, 15]
for value in hp:
    if value == 0:
        hp.remove(value)
print(hp)

# The safe way: build a new list of the items to keep.
hp = [30, 0, 0, 15]
alive = []
for value in hp:
    if value > 0:
        alive.append(value)
hp = alive
print(hp)

# The same with a comprehension.
hp = [30, 0, 0, 15]
hp = [value for value in hp if value > 0]
print(hp)
