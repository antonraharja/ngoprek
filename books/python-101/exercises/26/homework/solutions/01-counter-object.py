# Homework 26, problem 1 -- solution.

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
counter.inc()
counter.inc()
counter.inc()
print(counter.get())   # 3

counter.reset()
print(counter.get())   # 0
