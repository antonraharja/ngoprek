# Chapter 18 example: for loops with range().
#
# Run with: python exercises/18/01-for-loop.py

# range(1, 4) gives 1, 2, 3 (it stops before 4)
for lap in range(1, 4):
    print("Lap", lap)
print("Race over.")

# range(5) gives 0, 1, 2, 3, 4
for i in range(5):
    print(i)

# _ is a name for a loop variable you do not use
for _ in range(3):
    print("Hip hip hooray!")
