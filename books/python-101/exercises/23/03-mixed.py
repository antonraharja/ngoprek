# Chapter 23 example: a list of dictionaries, one per player.
#
# Run with: python exercises/23/03-mixed.py

leaderboard = [
    {"name": "Keiko", "score": 120},
    {"name": "Budi", "score": 95},
    {"name": "Sari", "score": 140},
]

print(leaderboard[0]["name"])

for number, entry in enumerate(leaderboard, 1):
    print(f"{number}. {entry['name']}: {entry['score']}")

total = 0
for entry in leaderboard:
    total = total + entry["score"]
print("Total:", total)
