# 34a. Delta time and a Player class: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/34/homework/solutions/05-dt-ball.py
```

## Problem 1: Delta time ball

**Problem.** A ball that moves in pixels per second and bounces off the
edges.

**How to think about it.** Do everything with the exact position `x`,
`y`: move it by `vx * dt` and `vy * dt`, check the edges, and only at
the end copy it into the rect. `x` and `y` are the top-left corner of a
40x40 ball, so the right edge is reached when `x` is bigger than
`800 - 40`.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time ball")
clock = pygame.time.Clock()

x = 380.0
y = 280.0
vx = 240    # pixels per second, along x
vy = 160    # pixels per second, along y
ball = pygame.Rect(round(x), round(y), 40, 40)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    x += vx * dt
    y += vy * dt

    # x and y are the top-left corner; the ball is 40 pixels wide and tall
    if x < 0:
        x = 0
        vx = abs(vx)
    if x > 800 - 40:
        x = 800 - 40
        vx = -abs(vx)
    if y < 0:
        y = 0
        vy = abs(vy)
    if y > 600 - 40:
        y = 600 - 40
        vy = -abs(vy)

    ball.x = round(x)
    ball.y = round(y)

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
    pygame.display.flip()

pygame.quit()
```

**Common mistakes.**

- Moving the rect with `ball.x += vx * dt`. The rect drops the
  decimals: at 60 fps the step of 240 x 0.016 = 3.84 pixels becomes 3 on
  Windows and 4 on Ubuntu, so the speed is wrong and differs between
  systems.
- Checking the edges on `ball` and changing `x`. The rect still has last
  frame's position, so the check is always one frame late.

## Problem 2: Ball class

**Problem.** A `Ball` class with `update` and `draw`, and three balls in
a list.

**How to think about it.** Everything the two-ball solution of Chapter
34 kept in separate variables (`ax`, `ay`, `adx`, ...) becomes an
attribute: `self.x`, `self.y`, `self.vx`, `self.vy`. The bounce code is
written once, in `update`, and works for every ball, because `self`
is whichever ball the method was called on.

**Worked solution.**

```python
import pygame

WIDTH = 800
HEIGHT = 600


class Ball:
    def __init__(self, x, y, vx, vy, color):
        self.x = x          # center, can have decimals
        self.y = y
        self.vx = vx        # pixels per second
        self.vy = vy
        self.color = color
        self.radius = 20

    def update(self, dt):
        self.x += self.vx * dt
        self.y += self.vy * dt
        if self.x - self.radius < 0:
            self.x = self.radius
            self.vx = abs(self.vx)
        if self.x + self.radius > WIDTH:
            self.x = WIDTH - self.radius
            self.vx = -abs(self.vx)
        if self.y - self.radius < 0:
            self.y = self.radius
            self.vy = abs(self.vy)
        if self.y + self.radius > HEIGHT:
            self.y = HEIGHT - self.radius
            self.vy = -abs(self.vy)

    def draw(self, surface):
        center = (round(self.x), round(self.y))
        pygame.draw.circle(surface, self.color, center, self.radius)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Ball class")
clock = pygame.time.Clock()

balls = [
    Ball(200, 150, 240, 180, (255, 80, 80)),
    Ball(600, 400, -180, 300, (80, 180, 255)),
    Ball(400, 300, 120, -240, (120, 220, 120)),
]

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    for ball in balls:
        ball.update(dt)

    screen.fill((10, 10, 10))
    for ball in balls:
        ball.draw(screen)
    pygame.display.flip()

pygame.quit()
```

The list uses one line per ball so each one is easy to read and change.

**Common mistakes.**

- Forgetting `self.` inside a method, for example `x += vx * dt`. That
  gives `UnboundLocalError` or `NameError`, because `x` is not a variable
  in the method.
- Drawing inside `update`. The screen is filled after the update step,
  so the balls are painted over and nothing shows. Keep moving and
  drawing in separate methods, called in the update and draw steps.

## Challenge: Sprint

**Problem.** Hold left Shift to move at double speed in a different
color.

**How to think about it.** `update` already receives `keys`, so the
class can check `keys[pygame.K_LSHIFT]` itself. Do not change
`self.speed`: it is the normal speed and must stay the same. Work out
this frame's speed in a local variable `speed` and use that for the
four moves.

**Worked solution.**

```python
import pygame


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # normal speed, pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LSHIFT]:
            speed = self.speed * 2
            self.color = (255, 160, 60)
        else:
            speed = self.speed
            self.color = (80, 160, 255)

        if keys[pygame.K_LEFT]:
            self.x -= speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += speed * dt
        if keys[pygame.K_UP]:
            self.y -= speed * dt
        if keys[pygame.K_DOWN]:
            self.y += speed * dt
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
pygame.display.set_caption("Sprint")
clock = pygame.time.Clock()

player = Player(380, 280)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
```

**Common mistakes.**

- Doubling with `self.speed = self.speed * 2` while Shift is held. That
  doubles the speed again in every frame: after half a second the player
  is too fast to see.
- Using `KEYDOWN` for Shift. Sprinting lasts as long as the key is
  held, which is a job for `get_pressed`.

## Done?

Next is [Chapter 35](35-score-and-text.html).
