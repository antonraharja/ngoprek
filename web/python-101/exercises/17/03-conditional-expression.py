# Chapter 17 example: pick one of two values with `a if condition else b`.
#
# Run with: python exercises/17/03-conditional-expression.py

lives = 1
word = "life" if lives == 1 else "lives"
print(f"You have {lives} {word} left.")

lives = 3
word = "life" if lives == 1 else "lives"
print(f"You have {lives} {word} left.")
