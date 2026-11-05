# Rock-Paper-Scissors -- finished version.
# Run with: python projects/rock-paper-scissors/finished.py

import random

player = input("Choose rock, paper, or scissors: ")

# the computer picks one of three at random, without a list
roll = random.randint(1, 3)
if roll == 1:
    computer = "rock"
elif roll == 2:
    computer = "paper"
else:
    computer = "scissors"

print(f"The computer chose {computer}.")

rock_wins = player == "rock" and computer == "scissors"
paper_wins = player == "paper" and computer == "rock"
scissors_wins = player == "scissors" and computer == "paper"

if player != "rock" and player != "paper" and player != "scissors":
    print("That is not a valid choice.")
elif player == computer:
    print("It is a tie!")
elif rock_wins or paper_wins or scissors_wins:
    print("You win!")
else:
    print("You lose!")
