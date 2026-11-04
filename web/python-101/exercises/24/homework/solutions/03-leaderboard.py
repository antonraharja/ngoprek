# Homework 24 solution, problem 3: leaderboard.
# Run with: python exercises/24/homework/solutions/03-leaderboard.py

players = ["Ben", "Ada", "Cara", "Dan"]
players.sort()

for i, name in enumerate(players, 1):
    print(f"{i}. {name}")
