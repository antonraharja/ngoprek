-- Homework 18, challenge -- solution.

local function swap(a, b)
    return b, a
end

local x = 1
local y = 2

print("Before: x=" .. x .. " y=" .. y)
x, y = swap(x, y)
print("After:  x=" .. x .. " y=" .. y)
