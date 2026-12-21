# Part 7 mini-project: Collect-All-Coins

The book's last project uses all of Part 7: sprites and groups, pictures
and a sound, game states, and delta time. Five coins lie on the screen.
Collect all of them before the 30-second timer runs out.

## What to build

When the program runs:

1. A **title screen** shows the game's name, the goal, and
   `Press Space to start`.
2. Space starts a round (**play** state). The player picture appears in
   the center and five coin pictures appear at random places. No coin
   touches the player or another coin.
3. The arrow keys move the player at 300 pixels per second inside the
   window.
4. A coin the player touches disappears with a sound. The top-left
   corner shows `Coins: N / 5`.
5. The top-right corner shows `Time: N`, counting down from 30 in whole
   seconds.
6. When all five coins are collected, the **game over** state shows
   `You win!` in green. When the time runs out first, it shows
   `Time's up!` in red.
7. The game over screen waits one second, still reading events, then
   shows `Press Space for the title, Escape to quit.` Space goes back to
   the title screen, where Space starts a new round.
8. Escape or the X button ends the program at any time, in every state.

## Requirements

- `Player` and `Coin` are child classes of `pygame.sprite.Sprite`. Their
  `__init__` calls `super().__init__()` and sets `self.image` and
  `self.rect`.
- The coins are in a `pygame.sprite.Group`, drawn with `draw` and
  collected with `pygame.sprite.spritecollide`.
- The pictures and the sound are loaded from files, once, before the
  game loop.
- One variable `state` holds `"title"`, `"play"` or `"game_over"`.
- All timing uses `dt` from `clock.tick(60) / 1000`: the countdown and
  the one-second wait. No frame counting, no `pygame.time.wait`.

## Files

```text
projects/06a-collect-all-coins/
    collect_all_coins.py
    player.png
    coin.png
    coin.wav
```

`collect_all_coins.py` is a finished version to compare with. There is
no starter. Write your own version in your working folder as
`my_collect_all_coins.py`. Your program can load the pictures and the
sound from the project folder:

```python
player_image = pygame.image.load("projects/06a-collect-all-coins/player.png").convert_alpha()
```

Run your version with:

```bash
python my_collect_all_coins.py
```

To run the finished version:

```bash
python projects/06a-collect-all-coins/collect_all_coins.py
```

## How to approach it

Run the program after each step:

1. The window, the game loop with `dt`, and `state = "title"` with its
   title screen. Escape ends the program.
2. Space switches to `"play"`. Load the player picture and write the
   `Player` sprite (Chapter 36 and 36a); it moves in the play state.
3. Load the coin picture, write the `Coin` sprite, and put five coins
   in a group at random places. Draw the group.
4. Collect coins with `spritecollide(player, coins, True)`. Load the
   sound and play it for each coin collected.
5. Keep coins away from the player and from each other when you place
   them.
6. Add `time_left` and the two ends of a round: no coins left (win) or
   no time left (lose). Both switch to `"game_over"`.
7. Draw the game over screen, add the one-second wait, and let Space go
   back to the title.

## Hints

- Placing the coins is the ask-until-valid pattern: in a `while` loop
  that runs until the group has five coins, make a coin at a random
  place; if it touches the player's area or another coin, `continue`
  with the next try; otherwise add it to the group.
- `pygame.sprite.spritecollideany(coin, coins)` returns a sprite from
  `coins` that touches `coin`, or `None` if there is none. It checks a
  new coin against the coins already placed.
- `player.rect.inflate(120, 120)` is a rect 60 pixels bigger than the
  player on every side. A coin that touches it is too close.
- `coins.empty()` removes every sprite from the group. Call it before
  placing the coins of a new round.
- The number of coins collected is `5 - len(coins)`.
- Start a round in one place, the Space handler of the title state: a
  new `Player`, new coins, `time_left = 30`, then `state = "play"`.
- The one-second wait is a number that `dt` counts down in the
  `"game_over"` state, like the timer. Space works only when it is 0 or
  less. Because the game loop keeps running, Escape and the X button
  work during the wait. `pygame.time.wait(1000)` would freeze the window
  instead.
- If `pygame.mixer.Sound` stops with `pygame.error: mixer not
  initialized`, the computer has no working sound device (Chapter 36).

::: note
Draw the player with a group too: `players = pygame.sprite.Group(player)`
and `players.draw(screen)`. Then every picture on screen is drawn the
same way.
:::

## Optional stretch goals

- **Rounds.** After a win, the next round has one more coin and the same
  time. Show the round number.
- **Timer bar.** A bar at the bottom of the window shrinks as time runs
  out and turns red in the last 10 seconds.
- **Moving coins.** Give each coin a speed and an `update(dt)` method
  that bounces it off the walls; call `coins.update(dt)`.
- **Your own pictures and sounds.** Draw new PNG files, or record short
  WAV files, and load those instead.

None of these are required.

## Done?

When you can win, lose, and play again from the title screen, the
project and the book are done.

You started with `print("Hello")` and ended with a game with pictures,
sound and several screens. Chapter 36a lists documentation and ideas for
what to build next. Pick a small game, build it one step at a time, and
run it after every step.
