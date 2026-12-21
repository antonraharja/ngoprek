# Homework 30, problem 3 -- solution.
# A Switch that toggle() flips between on and off.
# Run with: python exercises/30/homework/solutions/03-switch.py

class Switch:
    def __init__(self):
        self._on = False

    def toggle(self):
        self._on = not self._on

    def is_on(self):
        return self._on


s = Switch()
print(s.is_on())
s.toggle()
print(s.is_on())
s.toggle()
print(s.is_on())
