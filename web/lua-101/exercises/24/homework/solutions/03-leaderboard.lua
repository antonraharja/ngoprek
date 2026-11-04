local players = {"Ben", "Ada", "Cara", "Dan"}
table.sort(players)
for i, name in ipairs(players) do
    print(i .. ". " .. name)
end
