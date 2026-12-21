# Chapter 12 example: f-strings with format specs.
#
# Run with: python exercises/12/02-format.py

name = "Keiko"
level = 7
hp = 95
price = 3.14159

print(f"{name} (Lv {level}) HP {hp}")
print(f"Price: {price:.2f}")

# The | marks show where each padded value starts and ends.
print(f"|{name:10}|{level:5}|")
print(f"|{name:>10}|{level:<5}|")

# Try changing the first f-string so the output reads:
#   Keiko has 95 HP at level 7
