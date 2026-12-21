# Chapter 26 example: a method without self. This file crashes on purpose.
# Python passes the object to step(), but step() has no parameter for it.
# Run with: python exercises/26/05-missing-self.py

class Counter:
    def __init__(self):
        self.count = 0

    def step():
        self.count = self.count + 1


counter = Counter()
counter.step()
