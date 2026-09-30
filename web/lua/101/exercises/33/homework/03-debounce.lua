-- Homework 33, problem 3 (Roblox): this fires too often. Add a debounce
-- so it prints "bang!" only once.
part.Touched:Connect(function(otherPart)
    print("bang!")
end)
