# Chapter 9 example: commas versus + glue.
# Commas put a space between the pieces. + glues them with nothing in
# between, so the spaces have to be inside the strings. str() turns a
# number into text, so + can glue it.
#
# Run with: python exercises/09/01-comma-vs-glue.py

print("Keiko", "Level", 7)
print("Keiko" + "Level" + str(7))
print("Keiko" + " Level " + str(7))
print("HP:", 95)
print("HP:" + str(95))
