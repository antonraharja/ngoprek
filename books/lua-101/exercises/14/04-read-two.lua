-- Chapter 14 example: two prompts, two reads.

io.write("First number:  ")
local a = tonumber(io.read())
io.write("Second number: ")
local b = tonumber(io.read())
print("Sum: " .. (a + b))
