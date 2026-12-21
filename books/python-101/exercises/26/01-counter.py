# Chapter 26 example: a Counter class with one method.
# The object keeps its count in an attribute; step() adds 1 to it.
# Run with: python exercises/26/01-counter.py

class Counter:
    def __init__(self):
        self.count = 0

    def step(self):
        self.count = self.count + 1


counter = Counter()
counter.step()
counter.step()
counter.step()
print(counter.count)

# Try this: add a reset() method that sets self.count back to 0.
# Call it below, then print counter.count again.
