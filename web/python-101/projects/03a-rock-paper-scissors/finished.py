# Part 4 second mini-project: Rock-Paper-Scissors -- finished version.
# First to 3 round wins takes the game.
#
# Run with: python projects/03a-rock-paper-scissors/finished.py

import random

player_score = 0
computer_score = 0

print("Rock-Paper-Scissors. First to 3 wins.")

while player_score < 3 and computer_score < 3:
    player = input("Your move (rock, paper, scissors): ").strip().lower()

    # check the move before the computer picks
    if player != "rock" and player != "paper" and player != "scissors":
        print("Please type rock, paper or scissors.")
        continue

    # the computer picks one of three at random, without a list
    roll = random.randint(1, 3)
    if roll == 1:
        computer = "rock"
    elif roll == 2:
        computer = "paper"
    else:
        computer = "scissors"
    print(f"The computer chose {computer}.")

    # each of these three variables holds True or False
    rock_wins = player == "rock" and computer == "scissors"
    paper_wins = player == "paper" and computer == "rock"
    scissors_wins = player == "scissors" and computer == "paper"

    if player == computer:
        print("Tie. Nobody scores.")
    elif rock_wins or paper_wins or scissors_wins:
        print("You win this round.")
        player_score = player_score + 1
    else:
        print("The computer wins this round.")
        computer_score = computer_score + 1

    print(f"Score: you {player_score}, computer {computer_score}")

if player_score == 3:
    print("You win the game!")
else:
    print("The computer wins the game.")
