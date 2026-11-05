local Players = game:GetService("Players")
part.Touched:Connect(function(otherPart)
    local character = otherPart.Parent
    if character == nil then return end

    local player = Players:GetPlayerFromCharacter(character)
    if player then
        print(player.Name .. " scored")
    end
end)
