# 31. From Lua to Luau — Homework solutions

These problems do not run in a terminal — they are Roblox snippets.
To actually try them, paste each into a `Script` inside Roblox
Studio and press **Play**.

## Problem 1 — Spot the difference

**Sample answers (at least three of):**

- The Lua version uses `io.read` for input; the Luau version reads
  data from in-world events instead.
- The Lua version calls `greet` directly; the Luau version connects
  `greet` to an event (`Players.PlayerAdded:Connect(...)`) and lets
  the engine call it.
- The Lua version uses `print(...)` which writes to the terminal;
  in Roblox, `print` writes to the Output panel inside Studio.
- The Luau version reads `player.Name` — a property of an Instance.
  Plain Lua has no such thing as an Instance.
- The Luau version uses `game:GetService("Players")` to find the
  Players service. Plain Lua has no `game` and no services.

Any three of these (or similar) count. The point is to notice that
the *logic* is the same; the *plumbing* around it changes.

## Problem 2 — Make a Part appear

**Worked solution.**

```lua
local part = Instance.new("Part")
part.Size = Vector3.new(4, 1, 4)
part.Position = Vector3.new(0, 10, 0)
part.BrickColor = BrickColor.new("Bright red")
part.Anchored = true
part.Parent = workspace
```

The order matters slightly: set every property *before* setting
`Parent`. Once a Part is parented to `workspace`, it appears in the
world. Setting properties before that avoids a moment where the
Part is visible at the wrong size or colour.

**Common mistakes.**

- Forgetting `part.Anchored = true`. Without it, the Part falls
  because gravity pulls it. For coins and decorations, you almost
  always want it anchored.
- Forgetting to set `Parent` at all. The Part exists but is not
  in `workspace`, so nobody sees it.

## Problem 3 — Wire up Touched

**Worked solution.**

```lua
part.Touched:Connect(function(other)
    print(other.Name .. " touched the part")
end)
```

Three things to notice:

- `:Connect(...)` registers the function. It does not run the
  function. The function runs later, when the event fires.
- The function receives the toucher as its one argument. Common
  names for it are `other`, `hit`, or `otherPart`.
- `print` in Roblox writes to the Output panel inside Studio, not
  to a terminal.

**Common mistakes.**

- Writing `part.Touched(function ...)` without `:Connect`. The
  result is an error — `Touched` is an event, not a function you
  call directly.
- Using `Touched:Wait()` instead of `:Connect`. `:Wait()` exists
  too, but it only catches *one* touch and then stops listening.
  For an event that should keep firing, use `:Connect`.

## Challenge — Blinking part

**Worked solution.**

```lua
local part = workspace.BlinkPart      -- assume a Part named BlinkPart

local red = BrickColor.new("Bright red")
local blue = BrickColor.new("Bright blue")

while true do
    part.BrickColor = red
    print("red")
    task.wait(1)
    part.BrickColor = blue
    print("blue")
    task.wait(1)
end
```

`task.wait(1)` pauses the script for one second. While the script
is paused, Roblox keeps doing everything else — physics, other
scripts, the player's input. When the second is up, the script
continues from the line after `task.wait`.

The loop is `while true` because the script should blink forever.
Roblox stops the script when the game stops; you do not have to
arrange a clean exit yourself.

**Common mistakes.**

- Using the older `wait(1)` (no `task.` prefix). It still works but
  is the legacy form, less accurate and on the way out. Use
  `task.wait` in new code.
- Forgetting `task.wait` and getting an infinite loop that locks
  Studio. Always include a wait inside any `while true` loop.

## Done?

The next four chapters go deeper into Roblox — **Instances and the
Explorer**, **Events and connections**, **Services and the data model**,
and **leaderstats and value objects** — and then Part 7's two
mini-projects, the Touch-to-Collect Coin and Collect-All-Coins, put it
all into real Studio scenes.
