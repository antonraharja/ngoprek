-- Chapter 33 example (Roblox): print which player touches the coin.
-- Needs a Part named Coin in Workspace.
local Players = game:GetService("Players")
local part = workspace.Coin

part.Touched:Connect(function(otherPart)
    local character = otherPart.Parent
    if character == nil then return end   -- the touching part was just removed

    local player = Players:GetPlayerFromCharacter(character)
    if player then
        print(player.Name .. " touched the coin.")
    end
end)
