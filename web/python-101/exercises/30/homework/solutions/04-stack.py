# Homework 30, challenge -- solution.
# The Chapter 26 Stack, redesigned so pop() and peek() never crash.
# Run with: python exercises/30/homework/solutions/04-stack.py

class Stack:
    def __init__(self):
        self._items = []

    def push(self, v):
        self._items.append(v)

    def is_empty(self):
        return len(self._items) == 0

    def pop(self):
        if self.is_empty():
            return None
        return self._items.pop()

    def peek(self):
        if self.is_empty():
            return None
        return self._items[-1]

    def size(self):
        return len(self._items)


s = Stack()
s.push("a")
s.push("b")
print(s.pop())
print(s.pop())
print(s.pop())
print(s.peek())
print(s.size())
