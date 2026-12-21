# Homework 16, problem 3 -- solution: Grade letter.
#
# Run with: python exercises/16/homework/solutions/03-grade-letter.py

score = int(input("Score (0-100): "))

if score >= 90:
    print("Grade: A")
elif score >= 80:
    print("Grade: B")
elif score >= 70:
    print("Grade: C")
elif score >= 60:
    print("Grade: D")
else:
    print("Grade: F")
