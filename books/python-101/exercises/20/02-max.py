# Chapter 20 example: find the largest of five typed numbers.
# biggest starts as None, meaning "no number seen yet".
#
# Run with: python exercises/20/02-max.py

biggest = None
for _ in range(5):
    n = int(input("Number: "))
    if biggest is None or n > biggest:
        biggest = n
print("Largest:", biggest)
