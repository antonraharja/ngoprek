-- Collect-All-Coins: coin manager.
-- Goes in a Script in ServerScriptService. Wires up every coin inside a
-- Folder named "Coins" in Workspace, and announces a win when the last
-- coin is collected.
local Players = game:GetService("Players")

-- WaitForChild pauses this script until the Coins folder exists.
local coinsFolder = workspace:WaitForChild("Coins")
local total = #coinsFolder:GetChildren()
local collected = 0

for _, coin in ipairs(coinsFolder:GetChildren()) do
    coin.Touched:Connect(function(otherPart)
        -- if this coin is already gone, ignore the touch
        if coin.Parent == nil then
            return
        end

        local character = otherPart.Parent
        if character == nil then
            return
        end

        local player = Players:GetPlayerFromCharacter(character)
        if player == nil then
            return
        end

        local leaderstats = player:FindFirstChild("leaderstats")
        if leaderstats == nil then
            return
        end

        local score = leaderstats:FindFirstChild("Coins")
        if score == nil then
            return
        end

        score.Value = score.Value + 1
        coin:Destroy()
        collected = collected + 1

        if collected >= total then
            print("All coins collected! The last one went to " .. player.Name .. ".")
        end
    end)
end
