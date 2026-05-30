-- Homework 08, problem 2 -- solution.

local function is_even(n)
    return n % 2 == 0
end

print(is_even(4))    -- true
print(is_even(7))    -- false
print(is_even(0))    -- true
print(is_even(-2))   -- true
