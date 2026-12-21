# Homework 12, problem 3 -- solution: One-line three-line poem.
#
# Prints three lines with one print call.
#
# Run with: python exercises/12/homework/solutions/03-three-line-poem.py

print("Code is poetry,\nbugs are typos,\nfix them and ship.")
# One print call produces three lines because the string itself holds
# two new-line characters. Python turns each \n into a new-line
# character when it reads the string in the code, before print runs.
