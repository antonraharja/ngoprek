# Chapter 13 example: += and -=, round(), and a float that is not exact.
#
# Run with: python exercises/13/06-update-and-round.py

hp = 100
hp -= 25
print(hp)
hp += 10
print(hp)

print(round(3.7))
print(round(3.14159, 2))
print(round(2.5))
print(round(3.5))

print(0.1 + 0.2)
print(round(0.1 + 0.2, 2))
