# Chapter 22 example: insert and remove.

fruits = ["apple", "banana"]

fruits.append("cherry")
fruits.append("date")

fruits.insert(0, "apricot")

# ", ".join(fruits) glues the items into one string. Chapter 24 covers it.
print(", ".join(fruits))   # apricot, apple, banana, cherry, date

fruits.pop(0)
fruits.pop()

print(", ".join(fruits))
