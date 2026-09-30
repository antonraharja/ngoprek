local leaderstats = player:FindFirstChild("leaderstats")
if leaderstats then
    local wins = leaderstats:FindFirstChild("Wins")
    if wins then
        wins.Value = wins.Value + 1
    end
end
