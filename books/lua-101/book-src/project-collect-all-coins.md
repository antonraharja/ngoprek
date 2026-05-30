# Part 7 mini-project: Collect-All-Coins

The very last project of the book builds on the Touch-to-Collect Coin.
Instead of one coin, you scatter several, count how many a player has
picked up, and announce a win when the last one is gone. It uses
everything from Part 7 at once: Instances, events, services, and
leaderstats — plus a loop over many objects from Part 6.

## What to build

When the experience runs:

1. Each player gets a `leaderstats` folder with a `Coins` value starting
   at `0` (the same setup as the previous project).
2. Several coins sit in the world, gathered inside one Folder.
3. Walking into a coin adds `1` to that player's `Coins` and removes the
   coin.
4. When the **last** coin is collected, the game prints a win message.

## Files

Two scripts are in `projects/collect-all-coins/`:

- `player-setup.lua` — a `Script` in **ServerScriptService**. Builds
  `leaderstats` and `Coins` for each joining player.
- `coins-manager.lua` — a `Script` in **ServerScriptService**. Finds
  every coin in the `Coins` folder, wires up each one's `Touched` event,
  counts collections, and announces the win.

## Studio setup, step by step

1. **Open Studio** with the **Baseplate** template.
2. **Make a Coins folder.**
    - In the **Explorer**, right-click **Workspace** → **Insert Object**
      → **Folder**. Rename it `Coins` (F2).
3. **Add some coins.**
    - Right-click the **Coins** folder → **Insert Object** → **Part**.
    - For that Part set, in **Properties**: `Anchored` = `true`,
      `Shape` = `Cylinder` (optional), `Size` = `2, 0.4, 2`,
      `BrickColor` = `Bright yellow`, and a `Position` the player can
      reach.
    - **Duplicate** it (right-click → **Duplicate**) a few times and
      spread the copies around. Each copy stays inside the `Coins`
      folder.
4. **Add the two scripts.**
    - Right-click **ServerScriptService** → **Insert Object** →
      **Script**. Rename it `PlayerSetup` and paste
      `player-setup.lua`.
    - Add a second **Script** named `CoinsManager` and paste
      `coins-manager.lua`.
5. **Test it.** Press **Play**, walk over every coin, and watch the
   leaderboard climb. When the last coin vanishes, the **Output** panel
   prints the win message.

## How the code works

- `coins-manager.lua` starts by counting the coins with
  `#coinsFolder:GetChildren()` — the list length from Chapter 22.
- It then loops over the coins (Chapter 28's "many objects" idea) and
  connects each coin's `Touched` event (Chapter 33).
- Each handler finds the player (Chapter 33), bumps their `Coins` value
  (Chapter 35), removes the coin, and adds one to a shared `collected`
  counter (the count pattern from Chapter 20).
- When `collected` reaches `total`, the win message prints.

The `if coin.Parent == nil then return end` line is a debounce: once a
coin is destroyed its `Parent` becomes `nil`, so any leftover touches are
ignored.

## A bigger challenge (optional)

- **Per-player wins.** Give each player their own count so two players
  can race, and announce the first to collect a set number.
- **Respawn the coins.** After the win, wait a few seconds with
  `task.wait`, then `Clone` the coins back into the folder for another
  round.

## Done?

When several coins can be collected, the leaderboard counts them, and
the win fires on the last one — the project, and the book, are finished.

You started with words on paper and ended building a playable Roblox
scene. Every Roblox tutorial you find from here will read like the next
chapter of this one: same language, same patterns, just more services,
more events, and more kinds of Instance. Go make something.
