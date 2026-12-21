# Part 4 mini-project: Number Guessing Game -- finished version.
#
# Run with: python projects/03-number-guess/finished.py

import random

target = random.randint(1, 100)
attempts = 0

print("I am thinking of a number between 1 and 100.")

while True:
    text = input("Guess: ").strip()
    if not text.isdigit():
        print("Please type a whole number.")
        continue

    guess = int(text)
    attempts = attempts + 1

    if guess < target:
        print("Too low.")
    elif guess > target:
        print("Too high.")
    else:
        word = "attempt" if attempts == 1 else "attempts"
        print(f"Correct! You got it in {attempts} {word}.")
        break
