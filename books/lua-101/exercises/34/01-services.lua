-- Chapter 34 example (Roblox): get services and list the players.
local Players = game:GetService("Players")

for _, player in ipairs(Players:GetPlayers()) do
    print(player.Name)
end
