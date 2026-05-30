-- Chapter 10 example: a dictionary table.

local player = {
    name = "Keiko",
    level = 7,
    hp = 95,
    alive = true,
}

print(player.name)
print(player["level"])

local field = "hp"
print(player[field])

player.mana = 30
player.hp = 100
player.alive = nil

for k, v in pairs(player) do
    print(k, v)
end
