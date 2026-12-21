# Part 4 second mini-project: Rock-Paper-Scissors -- starter.
# First to 3 round wins takes the game.
# See the project page for the full description.
#
# Run with: python projects/03a-rock-paper-scissors/starter.py

import random

player_score = 0
computer_score = 0

print("Rock-Paper-Scissors. First to 3 wins.")

# TODO 1: write a loop that keeps going while neither score has
#         reached 3.

# Inside the loop:

# TODO 2: ask for the move with input(), then .strip() and .lower() it,
#         so " Rock " counts as "rock".

# TODO 3: if the move is not rock, paper or scissors, print a message
#         and ask again (continue), before the computer picks.

# TODO 4: pick the computer's move: random.randint(1, 3), then turn the
#         number into "rock", "paper" or "scissors" with if / elif / else.
#         Print what the computer chose.

# TODO 5: decide the round with if / elif / else:
#   - same move: a tie, nobody scores
#   - you win (rock beats scissors, paper beats rock, scissors beats
#     paper): add 1 to player_score
#   - otherwise: add 1 to computer_score
#   Print the score after each round.

# After the loop:

# TODO 6: print who won the game.
