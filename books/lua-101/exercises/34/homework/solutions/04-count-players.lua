local Players = game:GetService("Players")
local count = 0
for _, player in ipairs(Players:GetPlayers()) do
    count = count + 1
end
print(count .. " players connected")
