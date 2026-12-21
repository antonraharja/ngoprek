# 32. Drawing on screen: Homework solutions

Each solution is a complete pygame program. Run it from your working
folder with the path from its `Run with:` line, for example:

```bash
python exercises/32/homework/solutions/01-flag.py
```

## Try this: House scene

**How to think about it.** Pick the house body first, then place the
other shapes relative to it. The roof's two bottom corners sit on the
body's top edge, so they share its y value (280). The door's bottom edge
is the body's bottom edge: `y + height` of the door equals
`280 + 170 = 450`. The door is drawn after the body, or the body would
cover it.

**One possible answer** (`exercises/32/03-house.py`):

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Scene")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
WALL = (139, 90, 43)
ROOF = (200, 50, 50)
DOOR = (70, 40, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # House body: top-left corner (300, 280), 200 wide, 170 tall
    pygame.draw.rect(screen, WALL, (300, 280, 200, 170))

    # Roof: its two bottom corners sit on the top edge of the body (y = 280)
    pygame.draw.polygon(screen, ROOF, [(280, 280), (400, 160), (520, 280)])

    # Door: drawn after the body so it appears on top; bottom edge at y = 450
    pygame.draw.rect(screen, DOOR, (375, 370, 50, 80))

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Drawing the door before the body. The door is there, but the body
  paints over it.
- Giving the roof's bottom corners a y value other than 280, the body's
  top. A y larger than 280 makes the roof overlap the wall; a smaller y
  leaves a gap between roof and wall.

## Problem 1: Flag

**Problem.** Draw a flag with three horizontal stripes that fill the window.

**How to think about it.** Divide the window height by 3. Each stripe
is a rectangle spanning the full width at a different y position.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Flag")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((64, 64, 64))

    stripe_height = 600 // 3
    pygame.draw.rect(screen, (0, 57, 166), (0, 0, 800, stripe_height))
    pygame.draw.rect(screen, (255, 255, 255), (0, stripe_height, 800, stripe_height))
    pygame.draw.rect(screen, (255, 0, 0), (0, stripe_height * 2, 800, stripe_height))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Any three colors work. Each stripe's y position is `stripe_height`
times its number (0, 1, 2). The background is dark gray so that the
white stripe is visible against it; with a white background the middle
stripe would look like a gap.

**Common mistakes.**

- Hard-coding pixel positions like `0, 200, 400` instead of computing
  from `600 // 3`. Computing from one number means one edit if the
  height changes.

## Problem 2: Target

**Problem.** Three circles with the same center, in alternating colors.

**How to think about it.** Draw the largest circle first, then the
medium one on top, then the smallest. They all share the same center.
Different radii around the same center make rings.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Target")
clock = pygame.time.Clock()

cx, cy = 400, 300   # center

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((200, 200, 200))

    pygame.draw.circle(screen, (220, 0, 0),     (cx, cy), 150)
    pygame.draw.circle(screen, (255, 255, 255), (cx, cy), 100)
    pygame.draw.circle(screen, (220, 0, 0),     (cx, cy), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Drawing smallest first. The largest circle will paint over the smaller
  ones, leaving only one filled circle. Draw from back to front.

## Problem 3: Grid

**Problem.** A 4x4 grid of outlined cells using nested loops.

**How to think about it.** Divide the window into 4 equal columns and
4 equal rows. Each cell's top-left corner is at `(col * cell_w, row * cell_h)`.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Grid")
clock = pygame.time.Clock()

cols = 4
rows = 4
cell_w = 800 // cols
cell_h = 600 // rows

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))

    for row in range(rows):
        for col in range(cols):
            x = col * cell_w
            y = row * cell_h
            pygame.draw.rect(screen, (180, 180, 180), (x, y, cell_w, cell_h), 2)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

The thickness argument `2` draws only the border. Setting it to `0`
would fill each cell.

**Common mistakes.**

- Using `range(1, 5)` instead of `range(4)`. Both give four values,
  but with `range(1, 5)` the first cell starts at `1 * cell_w`, so the
  left column and top row are missing and the last ones are off the
  window. `range(4)` starts at 0, and `0 * cell_w` is the left edge.

## Challenge: Chessboard

**Problem.** An 8x8 chessboard where `(row + col) % 2 == 0` is light
and the rest is dark.

**How to think about it.** Same structure as the grid, but the fill
color depends on `(row + col) % 2`. Use filled rectangles (thickness 0).

**Worked solution.**

```python
import pygame

pygame.init()
SIZE = 600
screen = pygame.display.set_mode((SIZE, SIZE))
pygame.display.set_caption("Chessboard")
clock = pygame.time.Clock()

LIGHT = (240, 217, 181)
DARK  = (181, 136, 99)
CELLS = 8
cell = SIZE // CELLS

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((0, 0, 0))

    for row in range(CELLS):
        for col in range(CELLS):
            color = LIGHT if (row + col) % 2 == 0 else DARK
            x = col * cell
            y = row * cell
            pygame.draw.rect(screen, color, (x, y, cell, cell))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

A square 600x600 window divided by 8 gives cells of exactly 75 pixels
(`600 // 8` is 75 with nothing left over). `LIGHT if ... else DARK` is
the conditional expression from Chapter 17.

**Common mistakes.**

- Using a window that is not square (for example 800x600). `800 // 8`
  is 100 and `600 // 8` is 75, so cells would be rectangular rather than
  square.
  Either use a square window or use separate `cell_w` and `cell_h`.

## Done?

[Chapter 33](33-events-and-input.html) adds keyboard and mouse input so the program can react to
what the player does.
