-- Homework 33, problem 3 (Roblox): this fires too often. Add a debounce
-- so it prints "bang!" only once. Needs a Part named Coin in Workspace.
local part = workspace.Coin

part.Touched:Connect(function(otherPart)
    print("bang!")
end)
