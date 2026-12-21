# Homework 22, problem 2 -- solution: Insert and remove.
#
# Run with: python exercises/22/homework/solutions/03-insert-remove.py

fruits = ["apple", "banana", "cherry"]
print("Start:          ", fruits)

fruits.append("date")
print("After append:   ", fruits)

fruits.insert(0, "apricot")
print("After insert 0: ", fruits)

fruits.pop()
print("After pop:      ", fruits)

fruits.pop(1)
print("After pop 1:    ", fruits)

fruits.remove("cherry")
print("After remove:   ", fruits)
