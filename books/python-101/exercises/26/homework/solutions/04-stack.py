# Homework 26, challenge -- solution.
# A Stack that uses the end of a list as its top.
# Run with: python exercises/26/homework/solutions/04-stack.py

class Stack:
    def __init__(self):
        self.items = []

    def push(self, v):
        self.items.append(v)

    def pop(self):
        return self.items.pop()

    def peek(self):
        if len(self.items) == 0:
            return None
        return self.items[-1]

    def size(self):
        return len(self.items)


stack = Stack()
stack.push("a")
stack.push("b")
stack.push("c")
print(stack.size())
print(stack.peek())
print(stack.pop())
print(stack.pop())
print(stack.size())
