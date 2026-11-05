local Players = game:GetService("Players")
task.wait(5)
for _, player in ipairs(Players:GetPlayers()) do
    print(player.Name)
end
