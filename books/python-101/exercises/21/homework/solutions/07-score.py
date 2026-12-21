# Homework 21a, challenge -- solution: Score keeper.
#
# Run with: python exercises/21/homework/solutions/07-score.py

score = 0
history = []

def add_points(n):
    global score
    score = score + n
    history.append(f"+{n}")

def reset():
    global score
    score = 0

add_points(10)
add_points(5)
print(score)
print(history)

reset()
print(score)
