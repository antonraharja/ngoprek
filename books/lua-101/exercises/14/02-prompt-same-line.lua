-- Chapter 14 example: io.write keeps the cursor on the same line.

io.write("What is your name? ")
local name = io.read()
print("Hello, " .. name)
