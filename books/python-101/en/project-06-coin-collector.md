# Part 7 mini-project: Coin Collector

This project uses Chapters 31 to 35: a window, keyboard input, a
`Player` class that moves with delta time, collisions, text, and a timer.
One coin at a time sits on screen. Collect as many as you can in 30
seconds, then press R to try to beat your best score.

## What to build

When the program runs:

1. A window opens with a blue square (the player) and a yellow circle
   (the coin) on a dark gray background.
2. The arrow keys move the player at 300 pixels per second. The player
   cannot leave the window.
3. When the player touches the coin, the score goes up by 1 and the coin
   moves to a random place that does not touch the player.
4. A timer starts at 30 seconds and counts down in whole seconds.
5. The top line shows `Score: N` on the left, `Time: N` in the middle and
   `Best: N` on the right.
6. When the timer reaches 0, the round ends: the player stops, the coin
   disappears, and the center of the window shows `Time's up! Score: N`
   with `Press R to play again` under it. If the score beats the best
   score, it becomes the new best.
7. R (only after the round ended) starts a new round: score 0, timer 30,
   player back in the middle, new coin. The best score stays.
8. Escape or the X button ends the program at any time.

The best score is kept only while the program runs. Saving it to a file
is outside this book.

## Requirements

- A class `Player` with `__init__(self, x, y)`, `update(self, dt, keys,
  area)` and `draw(self, surface)`, as in Chapter 34a.
- A class `Coin` with `__init__`, `move(self, player_rect)` and
  `draw(self, surface)`. `move` picks a new random place that does not
  touch the player.
- The timer uses `dt` from `clock.tick(60) / 1000`, not a frame count.

## Files

```text
projects/06-coin-collector/
    coin_collector.py
```

`coin_collector.py` is a finished version to compare with. There is no
starter. Write your own version in your working folder as
`my_coin_collector.py`, so it does not replace the finished one, and run
it with:

```bash
python my_coin_collector.py
```

To run the finished version:

```bash
python projects/06-coin-collector/coin_collector.py
```

## How to approach it

Build it in steps, and run the program after each one:

1. Open the window and run the game loop with `dt`; nothing moves yet.
2. Add the `Player` class (copy it from Chapter 34a) and draw the
   player.
3. Add the `Coin` class. Draw a coin at a random place.
4. Check for a touch, add to the score, and move the coin.
5. Draw `Score: N`.
6. Add `time_left` and the countdown. Draw `Time: N`.
7. Add `game_over`: when the time is up, stop updating and show the
   message.
8. Add `best` and the R key.

## Hints

- The coin needs a `Rect` for collisions. Make it a square around the
  circle: for a radius of 15, `pygame.Rect(0, 0, 30, 30)`. Draw the
  circle at `self.rect.center`.
- Moving the coin: pick `self.rect.x` from 0 to `WIDTH -
  self.rect.width` and `self.rect.y` from 40 (under the text line) to
  `HEIGHT - self.rect.height`, with `random.randint`. Repeat while the coin's rect touches the player's rect (Chapter 34
  challenge).
- `screen.get_rect()` is the area for `player.update`.
- Show the seconds with `math.ceil(time_left)` (Chapter 35, Problem 2).
- `get_rect` places text by other points than the center too:
  `text.get_rect(midtop=(WIDTH // 2, 10))` puts the middle of the
  text's top edge at that point, `text.get_rect(topright=(WIDTH - 10,
  10))` its top-right corner.
- When R starts a new round, set every variable the round changed back
  to its start value: a new `Player(380, 280)`, `coin.move(...)`,
  `score`, `time_left` and `game_over`. Do not reset `best`.
- Check `event.key == pygame.K_r` only when `game_over` is `True`, or R
  restarts the round in the middle of play.

::: note
The program never waits with `pygame.time.wait` or a separate loop. The
end screen is part of the same game loop: `game_over` decides what is
updated and drawn, and events are read in every frame, so R, Escape and
the X button always work.
:::

## Optional stretch goals

- **Faster player.** Add 10 pixels per second to the player's speed for
  each coin. Reset it in a new round.
- **Shrinking coin.** Each coin shrinks by 5 pixels of radius per second.
  When it is gone, it moves to a new place without a point.
- **Two coins.** Keep a list of two `Coin` objects and check both.

None of these are required.

## Done?

The project is done when you can collect coins for 30 seconds, see the
end message, and start again with R while `Best:` keeps your best score.
Next, [Chapter 36](36-images-sound-and-sprites.html) replaces the
squares and circles with pictures and adds sound.
