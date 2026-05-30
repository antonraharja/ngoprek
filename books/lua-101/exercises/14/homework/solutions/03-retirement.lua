-- Homework 14, problem 3 -- solution.

io.write("Your current age: ")
local age = tonumber(io.read())

local years_left = 65 - age
print("You have " .. years_left .. " years until retirement.")
