# Chapter 23 example: creating, reading, changing and looping over a
# dictionary.
#
# Run with: python exercises/23/01-dict.py

player = {
    "name": "Keiko",
    "level": 7,
    "hp": 95,
    "alive": True,
}

print(player["name"])
print(player["level"])

field = "hp"
print(player[field])

player["mana"] = 30
player["hp"] = 100
del player["alive"]
print(player)

for key, value in player.items():
    print(key, value)
