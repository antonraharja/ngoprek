# 32. Instances and the Explorer

Chapter 31 introduced Roblox Studio and the idea that a Roblox
experience is a tree of **Instances**. This chapter slows down on that
tree: what an Instance is, how to see it in the **Explorer**, and how to
make and change Instances from code. Everything here runs inside a
`Script` in Studio, not in the terminal.

## The Explorer is the tree

Open Studio with the **Baseplate** template. The **Explorer** panel
(top right) shows the whole experience as a tree you can expand:

    game
     ├─ Workspace
     │   ├─ Baseplate
     │   └─ SpawnLocation
     ├─ Players
     ├─ ServerScriptService
     └─ ... more services

Every line in that tree is an **Instance**: a Part, a Folder, a Script,
a service. Each Instance has a **ClassName** (what kind it is, like
`Part`), a **Name** you can see in the Explorer, properties, and a
**Parent** — the Instance it sits inside.

## Making an Instance from code

`Instance.new("ClassName")` creates a new Instance. It is not in the
world yet — it exists on its own until you give it a parent:

```lua
local part = Instance.new("Part")
part.Name = "Platform"
part.Size = Vector3.new(8, 1, 8)
part.Position = Vector3.new(0, 5, 0)
part.Anchored = true
part.Parent = workspace
```

Read it top to bottom: make a Part, set its name, its size, its
position, anchor it so gravity does not pull it down, and finally place
it inside `workspace`. The moment `Parent` is set, the Part appears in
the world and in the Explorer.

`Vector3.new(x, y, z)` builds a 3D value for sizes and positions — `x`
is left/right, `y` is up/down, `z` is forward/back.

::: warn
Set the properties **before** setting `Parent`. Once a Part is parented
to `workspace` it is live in the world; setting size and colour first
avoids a flicker where the Part appears wrong for an instant.
:::

## Properties worth knowing

A `Part` has many properties. The ones you will use early:

| Property      | What it controls                                   |
|---------------|----------------------------------------------------|
| `Name`        | The label in the Explorer.                         |
| `Size`        | A `Vector3` — how big it is.                        |
| `Position`    | A `Vector3` — where its centre is.                 |
| `Anchored`    | `true` = ignores gravity and stays put.            |
| `BrickColor`  | Its colour, e.g. `BrickColor.new("Bright red")`.   |
| `Transparency`| `0` = solid, `1` = invisible.                      |
| `CanCollide`  | `true` = solid to players; `false` = walk through. |

```lua
part.BrickColor = BrickColor.new("Bright yellow")
part.Transparency = 0
part.CanCollide = true
```

## Walking the tree from code

You can find Instances the same way you read the Explorer — by walking
down from `game` or `workspace`:

- `workspace.Platform` — the child named `Platform` (errors if missing).
- `workspace:FindFirstChild("Platform")` — the same, but returns `nil`
  instead of erroring when it is not there. Safer to test with `if`.
- `instance:GetChildren()` — a list of an Instance's direct children,
  which you can loop over with `ipairs`.
- `instance:Destroy()` — removes an Instance from the tree for good.
- `instance:Clone()` — makes a copy you can re-parent.

```lua
local coin = workspace:FindFirstChild("Coin")
if coin then
    coin:Destroy()
end
```

These methods use the colon, because they are methods on the Instance —
exactly the `obj:method()` form from Chapter 26.

## Homework

These do not run in a terminal. Treat them as written exercises: write
the code, then check the solutions page. To really try them, paste each
into a `Script` under `ServerScriptService` in Studio and press
**Play**.

::: homework
### Problem 1 — Build a platform

Open `exercises/32/homework/01-platform.lua`. Write code that creates an
anchored Part named `Platform`, size `10, 1, 10`, at position `0, 8, 0`,
coloured `Bright green`, parented to `workspace`.

### Problem 2 — Set the properties in order

Open `exercises/32/homework/02-order.lua`. The snippet sets `Parent`
first and the size and colour afterwards. Reorder the lines so every
property is set *before* `Parent`, and add a one-line comment saying why.

### Problem 3 — Safe find

Open `exercises/32/homework/03-safe-find.lua`. Using
`FindFirstChild` and an `if`, write code that destroys a Part named
`OldWall` in `workspace` only if it exists, and otherwise prints
`nothing to remove`.

### Challenge — A row of pillars

Open `exercises/32/homework/04-pillars.lua`. Using a `for` loop, create
five anchored pillars (tall thin Parts) in a row, each a few studs apart
along the `x` axis. Set each pillar's `Position` from the loop counter.
:::

Stuck or finished? Open the
[homework solutions page](32-instances-and-explorer-solutions.html).
