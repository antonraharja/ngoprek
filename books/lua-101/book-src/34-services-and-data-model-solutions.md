# 34. Services and the data model — Homework solutions

Roblox snippets. The `.lua` files are in
`exercises/34/homework/solutions/`.

## Problem 1 — Get the services

**Worked solution.**

```lua
local Players = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")
```

Getting services into locals at the top of a script is the standard
opening of nearly every Roblox script.

## Problem 2 — List the players

**Worked solution.**

```lua
local Players = game:GetService("Players")

for _, player in ipairs(Players:GetPlayers()) do
    print(player.Name)
end
```

`GetPlayers` hands back a normal list, so the `ipairs` loop from
Chapter 22 walks it.

## Problem 3 — Server or client?

**Sample answer.** A `Script` in `ServerScriptService`. A coin that
appears for *everyone* is part of the shared world, and only the server
owns the shared world. A `LocalScript` would create the coin on a single
player's screen, so nobody else would see it.

## Challenge — Count the players

**Worked solution.**

```lua
local Players = game:GetService("Players")

local count = 0
for _, player in ipairs(Players:GetPlayers()) do
    count = count + 1
end
print(count .. " players connected")
```

This is the count pattern from Chapter 20, applied to the list of
players. (`#Players:GetPlayers()` would also give the number directly.)

## Done?

You can find any service and know where your code should live. The last
chapter of the book — **leaderstats and value objects** — uses these
services to build the score display every Roblox game has.
