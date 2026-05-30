-- Chapter 02 example: multi-assignment and the swap trick.

local name, level = "Keiko", 7
print(name, level)

local a, b = 1, 2
a, b = b, a
print(a, b)   -- 2  1
