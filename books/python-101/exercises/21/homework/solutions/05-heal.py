# Homework 21, challenge -- solution: Heal.
#
# Run with: python exercises/21/homework/solutions/05-heal.py

def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

def heal(hp, amount):
    return clamp(hp + amount, 0, 100)

def report(name, hp):
    print(f"{name} has {hp} HP")

report("Keiko", heal(hp=40, amount=30))
report("Budi", heal(90, 25))
report("Sari", 0)
