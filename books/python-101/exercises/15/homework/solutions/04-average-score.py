# Homework 15, challenge -- solution: Average score.
#
# Reads three round scores and prints the total and the average.
#
# Run with: python exercises/15/homework/solutions/04-average-score.py

round1 = int(input("Round 1 score: "))
round2 = int(input("Round 2 score: "))
round3 = int(input("Round 3 score: "))

total = round1 + round2 + round3
average = total / 3

print(f"Total: {total}")
print(f"Average: {average:.1f}")
