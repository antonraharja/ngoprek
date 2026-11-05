# Homework 23, problem 3 -- solution.

def lookup(d, key):
    if key in d:
        return d[key]
    return "(not found)"

player = {"name": "Keiko", "level": 7}

print(lookup(player, "name"))
print(lookup(player, "email"))

key = "level"
print(lookup(player, key))
