local Players = game:GetService("Players")
Players.PlayerAdded:Connect(function(player)
    print("Welcome, " .. player.Name .. "!")
end)
