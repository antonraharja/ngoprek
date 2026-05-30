-- Homework 28, problem 2 -- solution.
--
-- This script is for a `Script` instance in ServerScriptService.
-- It will not run under standalone `lua`.

local part = Instance.new("Part")
part.Size = Vector3.new(4, 1, 4)
part.Position = Vector3.new(0, 10, 0)
part.BrickColor = BrickColor.new("Bright red")
part.Anchored = true
part.Parent = workspace
