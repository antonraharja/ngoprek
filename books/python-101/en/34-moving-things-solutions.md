# 34. Moving things: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/34/homework/solutions/01-clamped-mover.py
```

## Try this: Bouncing ball

**How to think about it.** The ball is a `Rect` that moves by `dx` and
`dy` in every frame. After moving, the four bounce checks from the
chapter put it back on the edge it crossed and set the direction away
from that edge.

**One possible answer.**

```python
ball = pygame.Rect(380, 280, 40, 40)
dx = 3
dy = 2

# In the update step:
ball.x += dx
ball.y += dy
if ball.left < 0:
    ball.left = 0
    dx = abs(dx)
if ball.right > 800:
    ball.right = 800
    dx = -abs(dx)
if ball.top < 0:
    ball.top = 0
    dy = abs(dy)
if ball.bottom > 600:
    ball.bottom = 600
    dy = -abs(dy)

# In the draw step:
pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
```

**Common mistakes.**

- Creating the `Rect` and `dx`, `dy` inside the game loop. They are then
  reset in every frame and the ball never gets anywhere.

## Problem 1: Clamped mover

**Problem.** A square that moves with the arrow keys and never leaves
the window.

**How to think about it.** Move first, then fix the position: after the
`get_pressed` checks, the square may be a few pixels past an edge, and
the checks push it back before it is drawn. The four checks and
`clamp_ip` do the same job; the solution keeps the checks as comments so
you can compare.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Clamped Mover")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 60, 60)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        rect.x -= speed
    if keys[pygame.K_RIGHT]:
        rect.x += speed
    if keys[pygame.K_UP]:
        rect.y -= speed
    if keys[pygame.K_DOWN]:
        rect.y += speed

    # Step 1: the four checks
    # if rect.left < 0:
    #     rect.left = 0
    # if rect.right > 800:
    #     rect.right = 800
    # if rect.top < 0:
    #     rect.top = 0
    # if rect.bottom > 600:
    #     rect.bottom = 600

    # Step 2: one line does the same
    rect.clamp_ip(screen.get_rect())

    screen.fill((20, 20, 40))
    pygame.draw.rect(screen, (100, 200, 255), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Checking `rect.x > 800` for the right edge. `rect.x` is the left edge;
  the square is already 60 pixels outside by then. Use `rect.right`,
  which is `rect.x + rect.width`.
- Writing `rect.clamp_ip(screen)`. The argument must be a `Rect`;
  `screen` is a Surface. Use `screen.get_rect()`.

## Problem 2: Two balls

**Problem.** Two balls that bounce off all four walls on their own.

**How to think about it.** Each ball has its own center and velocity
variables. The bounce checks are the same as in the chapter, but the
position is the center of a circle, so the left edge of the ball is
`ax - radius` and the right edge `ax + radius`. Write the checks for one
ball, test them, then copy them for the second ball and rename the
variables. (Chapter 34a turns this repetition into a `Ball` class.)

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Two Balls")
clock = pygame.time.Clock()

WIDTH = 800
HEIGHT = 600
radius = 20

# Ball a: center (ax, ay), velocity (adx, ady)
ax = 200
ay = 150
adx = 4
ady = 3

# Ball b: center (bx, by), velocity (bdx, bdy)
bx = 600
by = 400
bdx = -3
bdy = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    ax += adx
    ay += ady
    if ax - radius < 0:
        ax = radius
        adx = abs(adx)
    if ax + radius > WIDTH:
        ax = WIDTH - radius
        adx = -abs(adx)
    if ay - radius < 0:
        ay = radius
        ady = abs(ady)
    if ay + radius > HEIGHT:
        ay = HEIGHT - radius
        ady = -abs(ady)

    bx += bdx
    by += bdy
    if bx - radius < 0:
        bx = radius
        bdx = abs(bdx)
    if bx + radius > WIDTH:
        bx = WIDTH - radius
        bdx = -abs(bdx)
    if by - radius < 0:
        by = radius
        bdy = abs(bdy)
    if by + radius > HEIGHT:
        by = HEIGHT - radius
        bdy = -abs(bdy)

    screen.fill((10, 10, 10))
    pygame.draw.circle(screen, (255, 80, 80), (ax, ay), radius)
    pygame.draw.circle(screen, (80, 180, 255), (bx, by), radius)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Checking `ax < 0` instead of `ax - radius < 0`. The center can still
  be inside the window while half of the ball is already out.
- Missing one variable when copying the checks for ball b, for example
  `bx += adx`. Both balls then share one velocity.

## Problem 3: Follow the mouse

**Problem.** A square moves toward the mouse, at most `speed` pixels per
frame along each axis.

**How to think about it.** `gap_x = mx - rect.centerx` is how far the
mouse is to the right of the square's center (negative: to the left).
If the gap is bigger than one step, take one step toward the mouse. If
it is smaller, one step would go past the mouse, so put the center
exactly on it instead. Do the same for y.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Follow Mouse")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 50, 50)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    mx, my = pygame.mouse.get_pos()
    gap_x = mx - rect.centerx
    gap_y = my - rect.centery

    # Far away: take one step. Close: land exactly on the mouse.
    if gap_x > speed:
        rect.x += speed
    elif gap_x < -speed:
        rect.x -= speed
    else:
        rect.centerx = mx

    if gap_y > speed:
        rect.y += speed
    elif gap_y < -speed:
        rect.y -= speed
    else:
        rect.centery = my

    screen.fill((20, 20, 20))
    pygame.draw.rect(screen, (255, 200, 50), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Always taking a full step, without the `else` branch. Near the mouse,
  the square steps past it, then back, and shakes.
- Comparing with `rect.x` instead of `rect.centerx`. The square then
  stops with its top-left corner on the mouse, not its center.

## Challenge: Collect a target

**Problem.** Touching the target prints `collected!` and moves the
target somewhere that does not overlap the player.

**How to think about it.** `random.randint(a, b)` (Chapter 13) picks the
new position. The target must fit inside the window, so its x goes from
0 to `800 - target.width`. To avoid the player, use the ask-until-valid
pattern from Chapter 18: keep picking a new position until one does not
overlap, then `break`.

**Worked solution.**

```python
import random

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Collect Target")
clock = pygame.time.Clock()

player = pygame.Rect(370, 270, 50, 50)
target = pygame.Rect(100, 100, 40, 40)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        player.x -= speed
    if keys[pygame.K_RIGHT]:
        player.x += speed
    if keys[pygame.K_UP]:
        player.y -= speed
    if keys[pygame.K_DOWN]:
        player.y += speed
    player.clamp_ip(screen.get_rect())

    if player.colliderect(target):
        print("collected!")
        # Pick positions until one does not overlap the player
        while True:
            target.x = random.randint(0, 800 - target.width)
            target.y = random.randint(0, 600 - target.height)
            if not target.colliderect(player):
                break

    screen.fill((20, 20, 30))
    pygame.draw.circle(screen, (255, 220, 0), target.center, target.width // 2)
    pygame.draw.rect(screen, (100, 200, 255), player)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Collecting the target once prints this.

Output:

```text
collected!
```

**Common mistakes.**

- Using `random.randint(0, 800)` for x. The target can then appear
  partly or fully outside the window.
- Not checking the new position against the player. If it lands under
  the player, it is collected again in the next frame, and `collected!`
  prints twice for one touch.

## Done?

Continue with [Chapter 34a](34a-delta-time-and-a-player-class.html).
