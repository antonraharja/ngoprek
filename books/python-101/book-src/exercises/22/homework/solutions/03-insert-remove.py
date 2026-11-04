# Homework 22, problem 3 -- solution.

lst = ["apple", "banana", "cherry"]

def show(label):
    print(label + ": " + ", ".join(lst))

show("Start          ")
lst.append("date")
show("After append   ")
lst.insert(0, "apricot")
show("After insert@0 ")
lst.pop()
show("After remove   ")
lst.pop(1)
show("After remove@1 ")
