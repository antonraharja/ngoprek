# 33. Events and connections — Homework solutions

Roblox snippets — paste into a `Script` in Studio to try them. The
`.lua` files are in `exercises/33/homework/solutions/`.

## Problem 1 — Touched printer

**Worked solution.**

```lua
part.Touched:Connect(function(otherPart)
    print(otherPart.Name .. " touched it")
end)
```

`:Connect` registers the function; it runs each time something touches
the Part, with the touching Part handed in as `otherPart`.

## Problem 2 — Greet on join

**Worked solution.**

```lua
local Players = game:GetService("Players")

Players.PlayerAdded:Connect(function(player)
    print("Welcome, " .. player.Name .. "!")
end)
```

`PlayerAdded` fires once per joining player, handing you the `player`.

## Problem 3 — Add a debounce

**Worked solution.**

```lua
local collected = false

part.Touched:Connect(function(otherPart)
    if collected then return end
    collected = true
    print("bang!")
end)
```

The early `return` swallows every touch after the first, so `bang!`
prints exactly once.

**Common mistakes.**

- Declaring `collected` *inside* the connected function. It would reset
  to `false` on every touch and never actually block anything. The flag
  must live outside, so it persists between touches.

## Challenge — Player-only touch

**Worked solution.**

```lua
local Players = game:GetService("Players")

part.Touched:Connect(function(otherPart)
    local character = otherPart.Parent
    local player = Players:GetPlayerFromCharacter(character)
    if player then
        print(player.Name .. " scored")
    end
end)
```

`GetPlayerFromCharacter` returns `nil` for anything that is not part of
a player's character, so the `if player` guard ignores stray bricks and
only reacts to real players.

## Done?

You can make code react to the world: touches, joins, and more, with
debounces to keep them sane. Next, **Services and the data model** maps
out the big containers — `Workspace`, `Players`, and the rest — that
your scripts reach into.
