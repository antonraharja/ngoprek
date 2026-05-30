-- Chapter 14 example: read a number with tonumber.

io.write("Enter a number: ")
local text = io.read()
local n = tonumber(text)
print("Twice that is " .. (n * 2))
