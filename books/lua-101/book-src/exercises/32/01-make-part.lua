-- Chapter 32 example (Roblox): paste into a Script in ServerScriptService.
-- Creates an anchored platform in the world.
local part = Instance.new("Part")
part.Name = "Platform"
part.Size = Vector3.new(8, 1, 8)
part.Position = Vector3.new(0, 5, 0)
part.Anchored = true
part.BrickColor = BrickColor.new("Bright yellow")
part.Parent = workspace
