# Homework 30, problem 2 -- solution.
# Health that heal() and damage() keep between 0 and max_hp.
# Run with: python exercises/30/homework/solutions/02-health.py

class Health:
    def __init__(self, max_hp):
        self.max_hp = max_hp
        self._hp = max_hp

    def heal(self, n):
        if n < 0:
            return
        self._hp = self._hp + n
        if self._hp > self.max_hp:
            self._hp = self.max_hp

    def damage(self, n):
        if n < 0:
            return
        self._hp = self._hp - n
        if self._hp < 0:
            self._hp = 0

    def get(self):
        return self._hp


h = Health(100)
h.damage(30)
print(h.get())
h.heal(1000)
print(h.get())
h.damage(9999)
print(h.get())
