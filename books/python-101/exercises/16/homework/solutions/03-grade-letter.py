# Homework 16, problem 3 -- solution: Grade with plus and minus.
#
# Run with: python exercises/16/homework/solutions/03-grade-letter.py

score = int(input("Score (0-100): "))

if score >= 90:
    letter = "A"
elif score >= 80:
    letter = "B"
elif score >= 70:
    letter = "C"
elif score >= 60:
    letter = "D"
else:
    letter = "F"

last_digit = score % 10

if letter == "F":
    sign = ""
elif score == 100 or last_digit >= 7:
    sign = "+"
elif last_digit <= 2:
    sign = "-"
else:
    sign = ""

print("Grade: " + letter + sign)
