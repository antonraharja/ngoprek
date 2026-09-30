-- Chapter 14 example: slicing a string with string.sub.
local word = "dragon"
print(string.sub(word, 1, 3))   -- dra (first three)
print(string.sub(word, -3))     -- gon (last three)
