# Homework 26, problem 1 -- solution.
# A Counter class with inc(), get() and reset().
# Run with: python exercises/26/homework/solutions/01-counter-object.py

class Counter:
    def __init__(self):
        self.count = 0

    def inc(self):
        self.count = self.count + 1

    def get(self):
        return self.count

    def reset(self):
        self.count = 0


counter = Counter()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.reset()
print(counter.get())
