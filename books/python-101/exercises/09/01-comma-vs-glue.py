# Chapter 9 example: commas versus + glue, with numbers.
# Commas take numbers as they are and put a space between the pieces.
# + only glues strings, so str() turns each number into text first,
# and the spaces have to be inside the strings.
#
# Run with: python exercises/09/01-comma-vs-glue.py

print("Level", 7)
print("Level " + str(7))
print("Score:", 1200, "points")
print("Score: " + str(1200) + " points")
