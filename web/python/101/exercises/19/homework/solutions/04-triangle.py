for row in range(1, 7):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
for row in range(6, 0, -1):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
