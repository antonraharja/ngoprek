# Homework 22, problem 3 -- solution.

fruits = ["apple", "banana", "cherry"]

def show(label):
    print(label + ": " + ", ".join(fruits))

show("Start          ")
fruits.append("date")
show("After append   ")
fruits.insert(0, "apricot")
show("After insert@0 ")
fruits.pop()
show("After remove   ")
fruits.pop(1)
show("After remove@1 ")
