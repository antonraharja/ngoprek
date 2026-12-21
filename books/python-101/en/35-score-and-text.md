# 35. Score and text

Almost every game shows information on screen: a score, a timer, a
message when the player wins or loses. This chapter draws text, keeps a
score, centers a message, and ends a game with a win.

## Fonts

Before you can draw text, you need a **font** object: a typeface at one
size.

```python
font = pygame.font.Font(None, 36)
```

`None` means pygame's built-in font. It comes with pygame, so it looks
the same on Windows and Ubuntu. This book uses it everywhere.

`pygame.font.SysFont("arial", 36)` uses a font installed on the
computer instead. Arial is installed on Windows but not on a standard
Ubuntu. When the font is missing, pygame uses its built-in font (pygame-ce
also prints a warning in the terminal), so the
text can look different on another computer.

The number is the font size: a bigger number gives bigger text. It is
not the height in pixels; text from `Font(None, 32)` is about 23 pixels
tall.

Create fonts **once**, before the game loop. Creating a font reads a
font file, and doing that 60 times per second wastes time.

## Rendering text

`font.render(text, antialias, color)` turns a string into a Surface: a
small picture of the text.

```python
text = font.render("Hello, world!", True, (255, 255, 255))
```

- `text`: the string to draw. It must be a string; turn a number into
  one with an f-string or `str()`.
- `antialias`: `True` for smooth edges, `False` for jagged ones. Use
  `True`.
- `color`: the text color as an RGB tuple.

## Blitting

`screen.blit(surface, (x, y))` copies one surface onto another. **Blit**
is an old graphics word for "copy a block of pixels". The position is
where the top-left corner of the copied picture goes:

```python
score_text = font.render("Score: 0", True, (255, 255, 255))
screen.blit(score_text, (10, 10))
```

Call `blit` in the draw step, after `screen.fill` and before
`pygame.display.flip()`, like any other drawing.

## Showing a score

The score is a number variable. In every frame, render it into a new
text surface and blit that:

```python
score_text = font.render(f"Score: {score}", True, (255, 255, 255))
screen.blit(score_text, (10, 10))
```

Rendering a short line every frame is fast enough, and the screen always
shows the current value. Text that never changes, such as a title or
"You win!", can be rendered once before the loop and only blitted in the
loop.

## Centering text

A text surface has a `get_rect()` method that gives a `Rect` of its
size. With the keyword argument `center=`, the rect is placed with its
center at that point. `blit` accepts the rect as the position:

```python
message = font.render("Game Over", True, (255, 255, 255))
message_rect = message.get_rect(center=(400, 300))
screen.blit(message, message_rect)
```

The text is centered on `(400, 300)` whatever its length. For the
center of any window, use `screen.get_rect().center`.

::: try-this
Open `exercises/35/01-click-score.py`. Each left click adds 1 to the
score. Show `Score: N` at `(10, 10)`. When the score reaches 5, also
show `Done!` in the center of the window.
:::

## Winning: a game_over flag

To end a game, keep a `game_over` variable. It starts as `False`. When
the goal is reached, set it to `True`. While it is `True`, the game
ignores the player's moves and stops changing the score, but it keeps
drawing, with a message on top. It still reads events, so the X button
keeps working.

## A complete game: click the target

`exercises/35/02-click-target.py` puts everything together. A target
appears at a random place. Clicking it scores a point and moves it. Ten
points win. A `Target` class holds the target's rect and the code that
moves, tests and draws it.

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600
WIN_SCORE = 10


class Target:
    def __init__(self):
        self.radius = 30
        self.rect = pygame.Rect(0, 0, self.radius * 2, self.radius * 2)
        self.move()

    def move(self):
        # A random place that keeps the whole target inside the window,
        # below the score line
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.y = random.randint(50, HEIGHT - self.rect.height)

    def is_hit(self, pos):
        return self.rect.collidepoint(pos)

    def draw(self, surface):
        pygame.draw.circle(surface, (230, 60, 60), self.rect.center, self.radius)
        pygame.draw.circle(surface, (255, 255, 255), self.rect.center, self.radius // 2)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the target")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

# Text that never changes: render it once, before the loop
win_text = big_font.render("You win!", True, (255, 220, 0))
win_rect = win_text.get_rect(center=(WIDTH // 2, HEIGHT // 2))

target = Target()
score = 0
game_over = False

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.MOUSEBUTTONDOWN and not game_over:
            if event.button == 1 and target.is_hit(event.pos):
                score += 1
                target.move()

    # 2. Update
    if score >= WIN_SCORE:
        game_over = True

    # 3. Draw
    screen.fill((20, 20, 40))
    if not game_over:
        target.draw(screen)
    score_text = font.render(f"Score: {score}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    if game_over:
        screen.blit(win_text, win_rect)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/35/02-click-target.py
```

How it works:

- `__init__` calls `self.move()`: a method calls another method of the
  same object with `self.`. So a new target starts at a random place.
- `Target.move` picks a random position for the target's rect. The
  target stays inside the window and below the score line.
- `rect.collidepoint(pos)` is `True` when the point `pos` is inside the
  rect. The rect is the square around the circle, so a click just
  outside the circle, near a corner, also counts.
- `and not game_over` in the event check stops clicks from scoring after
  the win.
- `win_text` never changes, so it is rendered once before the loop.
  `score_text` changes, so it is rendered in every frame.
- Escape or the X button ends the program at any time.

## Homework

::: homework
### Problem 1: Score display

Open `exercises/35/homework/01-score-display.py`. Show a number that
starts at 0. Each press of the Up arrow adds 1; each press of the Down
arrow takes 1 away, but the number never goes below 0.

### Problem 2: Countdown

Open `exercises/35/homework/02-countdown.py`. Show a countdown from 10
to 0 in the center of the window. Keep the time left in seconds in
`time_left` and take `dt` (Chapter 34a) away from it in every frame. Show
whole seconds: `math.ceil(x)` (Chapter 13) rounds `x` up to a whole number, so
`math.ceil(9.2)` is `10` and `math.ceil(0.4)` is `1`. When the time is
up, stop counting, show `0`, and show `Time's up!` under it.

### Problem 3: Last key

Open `exercises/35/homework/03-last-key.py`. Show `Press a key` in the
center of the window. After each key press, show `Last key: ` and the
key's name instead, for example `Last key: left`, still centered.

### Challenge: Three lives

Open `exercises/35/homework/04-three-lives.py`. The player (the `Player`
class from Chapter 34a, already in the file) must stay away from three
red squares. Write a class `Enemy`: a 40x40 red square that moves toward
the player at 100 pixels per second along each axis. When an enemy
touches the player, the player loses a life and that enemy reappears at
a random place at least 150 pixels away from the player and below the
text lines (`y` from 80). The score is the number of whole
seconds survived. Show `Score: N` and `Lives: N`. At 0 lives, show
`Game Over` in the center and stop the game.

Hints: `for _ in range(3):` repeats three times; `_` is the name for a
loop variable you do not use (Chapter 18). `rect.inflate(300, 300)`
returns a new rect, 150 pixels bigger on every side, with the same
center. Take a step only when the gap between the centers is larger than
the step; otherwise the enemy jumps back and forth over the player's
center.
:::

Stuck or finished? Open the
[homework solutions page](35-score-and-text-solutions.html).

You can now build a whole small game. Next, build the
[Coin Collector](project-06-coin-collector.html) project with what
Chapters 31 to 35 taught. After it,
[Chapter 36](36-images-sound-and-sprites.html) adds images, sound and
game states.
