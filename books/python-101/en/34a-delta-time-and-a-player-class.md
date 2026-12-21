# 34a. Delta time and a Player class

Chapter 34 moved things by a number of pixels **per frame**. This page
makes the speed the same on every computer and puts the player's data
and code into a class.

## The problem with pixels per frame

`clock.tick(60)` makes the loop run *at most* 60 times per second. A
slow computer, or a busy one, can manage only 30. Then everything that
moves 4 pixels per frame moves 120 pixels per second instead of 240: the
whole game runs in slow motion.

You can see it yourself: in `exercises/34/03-touch-block.py`, change
`clock.tick(60)` to `clock.tick(30)` and run it. The square moves half
as fast.

## Delta time

The fix is to measure how long each frame took and move by
**speed x time**. `clock.tick(60)` returns the number of milliseconds
since the previous call. Divided by 1000, that is the frame's length in
seconds, called **delta time** or `dt` (delta means "change"; here, the
change in time).

This is `exercises/34/04-delta-time.py`. It prints `dt` for the first
five frames:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time")
clock = pygame.time.Clock()

frame = 0
running = True
while running:
    dt = clock.tick(60) / 1000   # seconds since the last frame
    frame += 1
    if frame <= 5:
        print(dt)

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    pygame.display.flip()

pygame.quit()
```

Run it:

```bash
python exercises/34/04-delta-time.py
```

Output:

```text
0.016
0.016
0.017
0.016
0.016
```

Each frame takes about 16 milliseconds, because 1 / 60 is 0.0166...
seconds. Your numbers may differ slightly.

`clock.tick` now sits at the **start** of the loop, so `dt` is ready
before the update step uses it. It still keeps the loop at 60 frames per
second.

::: note
On Windows, dragging the window by its title bar pauses the loop. When
you let go, the next `dt` is as long as the pause, and everything jumps
forward. A line right after `clock.tick`, `dt = min(dt, 0.05)`, limits
`dt` to 0.05 seconds, so the player cannot jump more than one small step.
:::

With `dt`, a speed is in **pixels per second**:

```python
speed = 300                 # pixels per second
x += speed * dt
```

At 60 fps, `dt` is about 0.0167 and the step is 5 pixels. At 30 fps,
`dt` is about 0.033 and the step is 10 pixels. Either way, the object
moves 300 pixels in one second.

`speed * dt` is almost never a whole number (300 x 0.017 = 5.1). That
is a problem for a `Rect`.

### A Rect stores whole numbers

A `Rect` keeps only whole numbers. Decimals you give it are lost. This
is `exercises/34/02-whole-numbers.py`:

```python
import pygame

rect = pygame.Rect(100, 100, 40, 40)
rect.x += 0.5
print(rect.x)
rect.x += 0.5
print(rect.x)
rect.x += 2.7
print(rect.x)

# A plain variable keeps the decimals
x = 100
x += 0.5
x += 0.5
x += 2.7
print(x)
print(round(x))
```

On Windows (pygame-ce) it prints this after the banner.

Output:

```text
100
100
102
103.7
104
```

On Ubuntu (pygame 2.6.1) it prints this after the warning and the
banner.

Output:

```text
101
102
105
103.7
104
```

The two versions throw the decimals away in different ways:

- pygame-ce **cuts** them off: 100.5 becomes 100, and 102.7 becomes
  102. Adding 0.5 twice leaves the rect where it was, so a speed of 0.5
  pixels per frame never moves a `Rect` at all.
- Ubuntu's pygame **rounds** to the nearest whole number: 100.5 becomes
  101, 101.5 becomes 102, and 104.7 becomes 105. The same speed of 0.5
  moves the rect a whole pixel every frame, twice as fast as it should.

Neither is right. The plain variable `x` keeps every decimal and ends at
103.7, and `round(x)` gives 104 on both systems.

::: warn
When a position can have decimals, keep it in your own variables, which
keep decimals, and copy it into the `Rect` every frame with
`rect.x = round(x)` and `rect.y = round(y)`.
:::

So the player keeps its position in its own variables `x` and `y` and
copies it into the rect with `round()` in every frame.

## A Player class

The player now has an exact position, a speed, a rect and a color, plus
code to move and draw it. Part 6 showed how a class keeps data and the
code that uses it together. `exercises/34/05-player-class.py`:

```python
import pygame


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        if keys[pygame.K_UP]:
            self.y -= self.speed * dt
        if keys[pygame.K_DOWN]:
            self.y += self.speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        pygame.draw.rect(surface, self.color, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Player class")
clock = pygame.time.Clock()

player = Player(380, 280)

running = True
while running:
    dt = clock.tick(60) / 1000   # seconds since the last frame

    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    # 3. Draw
    screen.fill((30, 30, 30))
    player.draw(screen)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

Run it:

```bash
python exercises/34/05-player-class.py
```

How it works:

- `self.x` and `self.y` are the exact position, with decimals.
  `self.rect` is a copy in whole numbers, used for drawing and, later,
  for collisions.
- `update` moves `self.x` and `self.y` by `self.speed * dt`, then copies
  them into the rect.
- `area.contains(self.rect)` is `True` when the rect is completely
  inside `area`. If it is not, `clamp_ip` moves the rect inside, and the
  fixed position is copied back into `self.x` and `self.y`. Without that
  copy, `self.x` would keep going past the edge and the next frame would
  put the rect outside again.
- The game loop is short now: it reads `dt`, passes it to
  `player.update`, and calls `player.draw`. A second player would be
  three more lines (create, update, draw), not twenty.

::: try-this
In `exercises/34/05-player-class.py`, change `clock.tick(60)` to
`clock.tick(20)` and run it. Hold an arrow key: the player crosses the
window in the same time as before, but the movement looks less smooth,
because there are fewer frames. Then try `self.speed = 600`: the player
now crosses the window in half the time. Put both values back when you
are done.
:::

## Homework

::: homework
### Problem 1: Delta time ball

Open `exercises/34/homework/05-dt-ball.py`. The ball moves 240 pixels
per second along x and 160 along y. Keep its position in `x` and `y`,
copy it into the rect with `round()` in every frame, and make it bounce
off all four edges.

### Problem 2: Ball class

Open `exercises/34/homework/06-ball-class.py`. Write a class `Ball` with
`__init__(self, x, y, vx, vy, color)`, a method `update(self, dt)` that
moves and bounces the ball, and a method `draw(self, surface)`. `x`, `y`
are the center; use a radius of 20. Put
three balls in a list and update and draw each one in every frame.

### Challenge: Sprint

Open `exercises/34/homework/07-sprint.py`. While the left Shift key
(`pygame.K_LSHIFT`) is held, the player moves at twice its speed and has
a different color. When Shift is released, speed and color go back to
normal. Change only the `Player` class.
:::

Stuck or finished? Open the
[homework solutions page](34a-delta-time-and-a-player-class-solutions.html).

Next is [Chapter 35](35-score-and-text.html): text, score, and winning
or losing.
