# 31. From Lua to Luau

Everything up to this chapter ran in the terminal with the `lua`
interpreter. From here on, the code runs inside **Roblox Studio**,
the editor that Roblox uses to build experiences. Studio runs its
own version of Lua called **Luau**. This chapter explains what is
the same, what is different, and where the new ideas come from.

## Luau vs Lua: what is the same

Almost everything you have learned applies in Luau without change:

- Types: nil, boolean, number, string, table, function.
- All the operators: arithmetic, comparison, logical, `..`, `#`.
- `local`, `if`, `elseif`, `else`, `end`, `while`, `repeat`, `for`,
  `break`, `return`.
- Functions, multiple return values, methods, the `self` parameter,
  the colon syntax.
- Tables as lists and dictionaries, `ipairs`, `pairs`,
  `table.insert`, `table.remove`, `#`.
- Metatables, `__index`, the `.new` / `:method` class pattern.
- Most of the `string` library (`string.format`, `string.upper`,
  `string.gmatch`, etc.) and the `math` library.

If you can write the inventory project from Part 6 in plain Lua, the
same code (minus the `io.*` calls and `print` to a terminal) drops
straight into a Luau script.

## What is different

Three categories of things change in Roblox.

### 1. Where the program runs

A terminal program has one entry point: the file you handed to
`lua`. A Roblox experience is a tree of **Instances** — Parts,
Scripts, Folders, Models — and code lives inside `Script` and
`LocalScript` objects attached to that tree. There is no single
`main.lua`. Each script runs independently when its enclosing
Instance starts to exist.

There are three kinds of script object:

- **`Script`** — runs on the **server**. It can change the world
  for everyone.
- **`LocalScript`** — runs on a **single player's** computer. Used
  for UI, camera, sound, anything that should only be local to one
  player.
- **`ModuleScript`** — like a plain Lua module from chapter 25.
  Returns a table; other scripts `require` it.

The book's mini-project uses one `Script` (server) and nothing else.

### 2. Built-in objects

Luau in Roblox gives you a bunch of names you do not have in plain
Lua:

| Name             | What it is                                       |
|------------------|--------------------------------------------------|
| `game`           | The root of the whole experience.                |
| `workspace`      | Shortcut for `game.Workspace`. Holds the world.  |
| `game.Players`   | The list of currently connected players.         |
| `script`         | The script you are inside (your own object).     |
| `Instance.new(class)` | Create a new Instance of the given class.   |
| `task.wait(seconds)`  | Pause this script for the given duration.   |
| `task.spawn(fn)` | Run `fn` in a new coroutine.                     |

You make objects with `Instance.new`:

```lua
local part = Instance.new("Part")
part.Name = "Coin"
part.Size = Vector3.new(2, 0.2, 2)
part.Position = Vector3.new(0, 5, 0)
part.BrickColor = BrickColor.new("Bright yellow")
part.Anchored = true
part.Parent = workspace
```

The first line creates a Part. The next lines set its **properties**.
The last line places it inside `workspace`, which is what actually
makes it appear in the world.

`Vector3.new(x, y, z)` and `BrickColor.new(name)` are factory
functions for Roblox-specific value types. Like `Instance.new`, they
return a value and take no further setup.

### 3. Events

In a terminal program, things happen because *you* ask: you call a
function, the function runs. In a game, things happen because *the
world* changes: a button is pressed, a part is touched, a player
joins. Roblox exposes these moments as **events**. You connect a
function to an event; the function runs whenever the event fires.

```lua
local part = workspace.Coin

part.Touched:Connect(function(other)
    print("Something touched the coin: " .. other.Name)
end)
```

What is happening:

- `part.Touched` is an **event** on the Part.
- `:Connect(...)` registers a function to run when the event fires.
- The function takes one argument — the other Part that did the
  touching.
- After this line runs, the script keeps running (no loop needed).
  Whenever any Part bumps into `part`, the function runs.

This is the part of Luau that is most unlike plain Lua. Once you
internalise it, most of Roblox programming is *write a function;
connect it to the right event*.

## Side-by-side: same logic, two flavours

A function that prints a greeting, twice:

```lua
-- Plain Lua (terminal)
local function greet(name)
    print("Hello, " .. name)
end

greet("Keiko")
greet("Roblox")
```

The same function inside a Roblox Script, called when a player joins:

```lua
-- Roblox Luau (Script in ServerScriptService)
local Players = game:GetService("Players")

local function greet(name)
    print("Hello, " .. name)
end

Players.PlayerAdded:Connect(function(player)
    greet(player.Name)
end)
```

The `greet` function is *identical*. What changed is the trigger —
in the terminal version you called `greet` directly; in the Roblox
version, the Roblox engine calls it for you each time a player
joins.

`game:GetService("Players")` is the idiomatic way to refer to the
Players service. `game.Players` works too, but `:GetService` is the
form Roblox documentation uses and it is safer if a service has not
been loaded yet.

## Installing Roblox Studio

To run anything from Part 7, you need Roblox Studio. It is a free
download:

1. Go to <https://create.roblox.com/>.
2. Sign in with the same account you use to play Roblox.
3. Click **Start Creating** — Studio downloads and installs.
4. After install, open Studio. Pick the **Baseplate** template.

A workspace with a flat grey plate opens. The left panel shows the
**Explorer** (the tree of Instances). The right panel shows the
**Properties** of whatever is selected. The bottom is the **Output**
panel — that is where `print` ends up.

The next four chapters go deeper into Studio — Instances, events,
services, and leaderstats — and then the Part 7 mini-projects put them
together into real, playable scenes.

## Homework

Most homework problems in this book ran in the terminal. The next
few do not run anywhere unless you have Studio open. Treat them as
*pen-and-paper* exercises: write the code, then check the solutions
page.

::: homework
### Problem 1 — Spot the difference

Open `exercises/31/homework/01-spot-the-difference.lua`. Two
snippets are inside, separated by a comment. List at least three
differences between the two scripts (one is plain Lua, one is
Roblox-style Luau). Write your answers in a multi-line comment at
the bottom of the file.

### Problem 2 — Make a Part appear

Open `exercises/31/homework/02-make-a-part.lua`. Write a script (no
function needed) that creates a red Part of size `4 x 1 x 4` at
position `0, 10, 0`, anchored, and parented to `workspace`. This
script would go inside a `Script` in `ServerScriptService` in
Studio.

### Problem 3 — Wire up Touched

Open `exercises/31/homework/03-wire-up-touched.lua`. Given a
variable `part` that already refers to a Part, write the snippet
that connects a function to the Part's `Touched` event. The
function should print `<otherName> touched the part` where
`<otherName>` is the `Name` property of the other Part.

### Challenge — Blinking part

Open `exercises/31/homework/04-blink.lua`. Inside a `while true do
... end` loop, alternate a Part's `BrickColor` between two colours
every second using `task.wait(1)`. Print a line each time the
colour changes so the Output panel shows progress.
:::

Stuck or finished? Open the
[homework solutions page](31-from-lua-to-luau-solutions.html).
