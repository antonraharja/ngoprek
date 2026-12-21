# Part 4 mini-project: Number Guessing Game -- starter.
#
# Finish this file so it plays a game of "guess the number".
# See the project page for the full description.
#
# Run with: python projects/03-number-guess/starter.py

import random

# TODO: pick a random target between 1 and 100 (call random.randint once).


# TODO: set an attempts counter to 0.


print("I am thinking of a number between 1 and 100.")

# TODO: write a while True loop that:
#   1. asks for a guess with input("Guess: ") and strips the spaces,
#   2. if the text is not a whole number (.isdigit()), prints
#      "Please type a whole number." and asks again (continue),
#   3. turns the text into a number with int() and adds 1 to attempts,
#   4. uses if / elif / else to print "Too low.", "Too high.", or
#      "Correct! You got it in N attempts." ("1 attempt" for one),
#   5. ends the loop with break when the guess equals the target.
