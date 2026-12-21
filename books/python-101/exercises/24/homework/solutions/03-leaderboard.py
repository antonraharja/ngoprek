# Homework 24, problem 3 -- solution: Leaderboard.
#
# Run with: python exercises/24/homework/solutions/03-leaderboard.py

players = ["ben", "Dan", "Ada", "cara"]
players.sort(key=str.lower)

for number, name in enumerate(players, 1):
    print(f"{number}. {name}")
