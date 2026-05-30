-- Homework 20, problem 1 -- solution.

local player = {
    name = "Keiko",
    class = "Mage",
    level = 7,
    alive = true,
}

for key, value in pairs(player) do
    print(key, value)
end
