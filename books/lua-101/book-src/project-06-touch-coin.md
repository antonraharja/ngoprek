# Part 6 mini-project: Touch-to-Collect Coin

The last project of the book is a real Roblox Studio scene: a coin
sitting in the world that gives the player a point when they touch
it, then disappears. It uses tables, methods, events, and one of the
Roblox-specific globals from chapter 14.

This is the first thing in the book that runs **inside Roblox
Studio**, not in the terminal. If you have not installed Studio yet,
go back to the end of chapter 14 and do that first.

## What to build

When the experience starts:

1. Each player gets a small **leaderstats** folder with a value
   called **Coins**, starting at `0`. The leaderboard at the top of
   the screen will show this automatically.
2. There is a yellow coin (a small Part) in the world.
3. When the player walks into the coin:
    - Their `Coins` value goes up by `1`.
    - The coin disappears.

## Files

Two short script files are in `projects/06-touch-coin/`:

- `player-setup.lua` — the code that goes inside a `Script` placed
  in **ServerScriptService**. It creates `leaderstats` and `Coins`
  for each joining player.
- `coin-touched.lua` — the code that goes inside a `Script` placed
  as a child of the Coin Part. It handles the touch.

The book repo also contains a `README.md` in that folder with a
short reminder of the Studio steps below.

## Studio setup, step by step

1. **Open Studio.** Use the **Baseplate** template. A flat grey
   plate appears.
2. **Insert the Coin Part.**
    - In the **Explorer** panel (top right), right-click
      **Workspace** and choose **Insert Object** -> **Part**.
    - Rename the new Part to `Coin` by selecting it and pressing
      **F2**, or by double-clicking its name in Explorer.
    - In the **Properties** panel, set:
        - `Anchored` = `true` (so it does not fall)
        - `Shape` = `Cylinder` (optional; makes it look like a coin)
        - `Size` = `2, 0.4, 2`
        - `BrickColor` = `Bright yellow`
        - `Position` = roughly `0, 5, 0` (or wherever the player can
          reach it from the spawn point)
3. **Add a Script to the Coin.**
    - Right-click the **Coin** in Explorer -> **Insert Object** ->
      **Script**.
    - The Script opens in the editor. Delete the example code and
      paste the contents of `projects/06-touch-coin/coin-touched.lua`.
4. **Add the player-setup Script.**
    - In Explorer, find **ServerScriptService**. Right-click it ->
      **Insert Object** -> **Script**.
    - Rename it `PlayerSetup`.
    - Paste the contents of `projects/06-touch-coin/player-setup.lua`.
5. **Test it.**
    - Click the **Play** button at the top.
    - A test character appears. Walk into the coin.
    - The leaderboard at the top right should show **Coins: 1**.
    - The coin disappears.
    - Stop with the **Stop** button (or close the test window).

## How the code maps to chapters

- **`coin-touched.lua`** uses an event handler — `:Connect` on
  `Touched` — exactly like chapter 14. The lookup of a Player from
  a touching Part is two lines of standard Lua: a function call and
  an `if`.
- **`player-setup.lua`** uses `Instance.new` (chapter 14), property
  assignment (`folder.Name = "leaderstats"`), and another event
  handler (`PlayerAdded`). It builds a small object tree inside each
  player.

You will see standard Lua underneath: `if`, function calls, dot
lookups, the colon syntax for methods. The Roblox-specific bits are
the names (`game`, `Players`, `Instance`) and the wiring (events).
Everything else is identical to the rest of the book.

## A bigger challenge (optional)

If the basic version works, try one of these:

- **Multiple coins.** Right-click the Coin in Explorer and choose
  **Duplicate**. Position the duplicate somewhere else. Each
  Coin has its own Script, so it just works.
- **Respawn.** Instead of destroying the Coin, hide it
  (`coin.Transparency = 1`, `coin.CanTouch = false`) for five
  seconds, then bring it back (`coin.Transparency = 0`,
  `coin.CanTouch = true`). Use `task.wait(5)` inside the touch
  handler.
- **A goal.** When a player reaches 5 coins, show a chat message
  like `<name> reached 5 coins!`. The message can use
  `game.StarterGui:SetCore("ChatMakeSystemMessage", { Text = ... })`.

None of these are required to consider the project finished.

## Done?

When the Play test shows the coin disappearing and the leaderboard
going up by 1, the project is complete — and so is this book.

You have written Lua programs that run from the terminal, organised
code into modules, built classes with inheritance, and crossed over
to Roblox Studio. From here, every Roblox tutorial you find online
will read like the next chapter of this one. The vocabulary is the
same. The new things are mostly more services, more events, and
more Instance types.

Good luck with the games. The terminal is still here when you need
it.
