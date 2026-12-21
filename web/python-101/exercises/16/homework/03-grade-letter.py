# Homework 16, problem 3: Grade with plus and minus.
#
# Prompt for a score 0-100 with input("Score (0-100): ").
# Find the letter:
#   A   if score >= 90
#   B   if score >= 80
#   C   if score >= 70
#   D   if score >= 60
#   F   otherwise
# Then add a sign from the last digit, score % 10:
#   "+" if the last digit is 7, 8 or 9, and always for 100
#   "-" if the last digit is 0, 1 or 2 (and the score is not 100)
#   no sign otherwise, and never a sign on an F
# Print it like "Grade: B+". 87 gives B+, 70 gives C-, 55 gives F.
#
# Run with: python exercises/16/homework/03-grade-letter.py

# Your code goes here:

