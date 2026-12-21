# Chapter 19 example: a 3x3 multiplication grid with nested loops.
# The outer loop makes the rows, the inner loop builds one row.
#
# Run with: python exercises/19/01-grid.py

for row in range(1, 4):
    line = ""
    for col in range(1, 4):
        line = line + str(row * col) + "\t"
    print(line)
