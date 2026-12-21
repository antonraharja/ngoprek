# Chapter 11 example: a variable on both sides of =.
#
# The right side is worked out first, using the current value of
# coins. The result then replaces the old value.
#
# Run with: python exercises/11/04-add-to-score.py

coins = 10
print(coins)

coins = coins + 5
print(coins)

coins = coins + 5
print(coins)
