# Chapter 23 example: a dictionary whose values are a dictionary and
# a list.
#
# Run with: python exercises/23/02-nested.py

player = {
    "name": "Keiko",
    "position": {"x": 0, "y": 5},
    "inventory": ["sword", "potion", "map"],
}

print(player["position"]["x"])
print(player["position"]["y"])
print(player["inventory"][0])

player["position"]["x"] = 3
player["inventory"].append("rope")
print(player)
