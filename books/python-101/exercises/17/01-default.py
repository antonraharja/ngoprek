# Chapter 17 example: a default value with `or`.
# Press Enter without typing a move and the program uses "rock".
#
# Run with: python exercises/17/01-default.py

move = input("Your move (Enter for rock): ").strip() or "rock"
print("You play " + move)
