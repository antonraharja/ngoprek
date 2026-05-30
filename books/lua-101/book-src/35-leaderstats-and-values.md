# 35. leaderstats and value objects

Almost every Roblox game shows a little scoreboard in the top-right
corner: coins, points, wins. Roblox builds that board for you
automatically — *if* you set up the data in one specific way. This last
chapter of the book shows the trick, which uses **value objects** and a
specially named folder called **leaderstats**.

## Value objects hold a single value

You have stored numbers and text in variables. Roblox also has Instances
whose whole job is to hold one value, so it can live in the tree and be
seen by the whole game:

| Value object  | Holds                  |
|---------------|------------------------|
| `IntValue`    | a whole number         |
| `NumberValue` | a number with decimals |
| `StringValue` | text                   |
| `BoolValue`   | `true` / `false`       |

You make one like any Instance, and read or change its contents through
its `.Value` property:

```lua
local coins = Instance.new("IntValue")
coins.Name = "Coins"
coins.Value = 0
-- later:
coins.Value = coins.Value + 1
```

## The leaderstats rule

Here is the magic rule: **if a `Player` has a child folder named exactly
`leaderstats`, Roblox shows every value object inside it on the
leaderboard** — using each value object's `Name` as the column heading.

So to give every player a "Coins" score, you build, for each player:

    Player
     └─ leaderstats   (a Folder)
         └─ Coins     (an IntValue, starting at 0)

## Building it when a player joins

Players appear over time, so you build their leaderstats in a
`PlayerAdded` handler (Chapter 33). This is a complete, working setup
script — a `Script` in `ServerScriptService`:

```lua
local Players = game:GetService("Players")

Players.PlayerAdded:Connect(function(player)
    local leaderstats = Instance.new("Folder")
    leaderstats.Name = "leaderstats"      -- the exact name matters
    leaderstats.Parent = player

    local coins = Instance.new("IntValue")
    coins.Name = "Coins"                  -- becomes the column heading
    coins.Value = 0
    coins.Parent = leaderstats
end)
```

Two names do all the work: the folder must be named `leaderstats`, and
the value object's name becomes the leaderboard column. Get those right
and the board appears on its own.

## Changing a score

Once the value object exists, scoring is one line — set its `.Value`.
From a coin's touch handler, you would find the player's `Coins` value
and bump it:

```lua
local leaderstats = player:FindFirstChild("leaderstats")
local coins = leaderstats:FindFirstChild("Coins")
coins.Value = coins.Value + 1
```

`FindFirstChild` (Chapter 32) is the safe way to reach into the tree —
it returns `nil` rather than erroring if something is missing, so a
careful script checks before using what it finds.

::: note
This is exactly the machinery behind the final mini-projects. The
Touch-to-Collect Coin sets up `leaderstats` here and adds a coin to it
on touch; Collect-All-Coins does the same across several coins.
:::

## Homework

The last homework of the book. Roblox snippets — write them, check the
solutions, and try them in Studio.

::: homework
### Problem 1 — A points value

Open `exercises/35/homework/01-points-value.lua`. Create an `IntValue`
named `Points`, starting at `0`. (Just the value object — no folder
yet.)

### Problem 2 — leaderstats on join

Open `exercises/35/homework/02-leaderstats.lua`. In a `PlayerAdded`
handler, give each joining player a `leaderstats` folder containing an
`IntValue` named `Wins` that starts at `0`.

### Problem 3 — Add a win

Open `exercises/35/homework/03-add-win.lua`. Given a `player`, safely
find their `leaderstats` then their `Wins`, and add `1` to its `Value`.
Use `FindFirstChild` and guard with `if`.

### Challenge — Two stats

Open `exercises/35/homework/04-two-stats.lua`. Extend the `PlayerAdded`
setup so each player gets *two* stats in their `leaderstats` folder:
`Coins` (an `IntValue` at `0`) and `Rank` (a `StringValue` set to
`"Novice"`).
:::

Stuck or finished? Open the
[homework solutions page](35-leaderstats-and-values-solutions.html).
