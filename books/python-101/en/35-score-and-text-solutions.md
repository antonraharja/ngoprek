# 35. Score and text: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/35/homework/solutions/01-score-display.py
```

## Try this: Click score

**How to think about it.** Three parts, one in each step of the loop:
add to `score` in the event loop, render and blit the score in the draw
step, and blit `Done!` only `if score >= 5`.

**One possible answer** for the event and draw steps:

```python
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                score += 1

    screen.fill((20, 20, 40))
    score_text = font.render(f"Score: {score}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))

    if score >= 5:
        done_text = font.render("Done!", True, (255, 220, 0))
        screen.blit(done_text, done_text.get_rect(center=(400, 300)))
```

**Common mistakes.**

- `if score == 5`. That works too, but `>= 5` keeps `Done!` on screen
  when the player keeps clicking.

## Problem 1: Score display

**Problem.** A number on screen that the Up and Down arrows change,
never below 0.

**How to think about it.** One number variable, two `KEYDOWN` checks.
Render the number in every frame, so the screen shows the new value in
the next frame.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Score Display")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 72)

value = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_UP:
                value += 1
            if event.key == pygame.K_DOWN:
                value = max(0, value - 1)

    screen.fill((20, 20, 40))
    text = font.render(str(value), True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

`max(0, value - 1)` gives the larger of `0` and `value - 1`, so the
value never goes below 0 without a separate `if`.

**Common mistakes.**

- Using `get_pressed` for the arrows. It is `True` in every frame while
  the key is held, so even a short press adds several. `KEYDOWN` happens
  once per press.
- `font.render(value, ...)` with the number itself. `render` needs a
  string: `str(value)`.

## Problem 2: Countdown

**Problem.** Count down from 10 to 0 with `dt`, then show
`Time's up!`.

**How to think about it.** `time_left` starts at `10.0` and loses `dt`
in every frame. It will not land exactly on 0, so when it goes below 0,
set it to 0; from then on, the `if time_left > 0` check stops the
counting. On screen, `math.ceil(time_left)` shows `10` during the first
second, `9` during the next, and so on, and `0` once the time is up.

**Worked solution.**

```python
import math

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Countdown")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 120)
small_font = pygame.font.Font(None, 48)

time_left = 10.0

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if time_left > 0:
        time_left -= dt
        if time_left < 0:
            time_left = 0

    screen.fill((20, 20, 40))

    seconds = math.ceil(time_left)
    number = font.render(str(seconds), True, (255, 255, 255))
    screen.blit(number, number.get_rect(center=(400, 260)))

    if time_left == 0:
        message = small_font.render("Time's up!", True, (255, 100, 100))
        screen.blit(message, message.get_rect(center=(400, 360)))

    pygame.display.flip()

pygame.quit()
```

**Common mistakes.**

- Showing `int(time_left)` instead of `math.ceil(time_left)`. `int` cuts
  the decimals off, so `9.98` shows `9`: the countdown starts at 9 and
  shows 0 for the whole last second.
- Counting frames and assuming 60 per second. On a slower computer the
  countdown takes longer than 10 seconds. `dt` measures real time.
- Not stopping at 0, so the number goes on to `-1`, `-2`, ...

## Problem 3: Last key

**Problem.** A centered message that shows the name of the last key
pressed.

**How to think about it.** The message is a string variable. The event
loop changes it; the draw step renders whatever it holds and centers the
result. Because the rect is made from the rendered text each frame, the
centering is right for any length.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Last Key")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 64)

message = "Press a key"

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            message = f"Last key: {pygame.key.name(event.key)}"

    screen.fill((20, 20, 40))
    text = font.render(message, True, (255, 255, 255))
    text_rect = text.get_rect(center=screen.get_rect().center)
    screen.blit(text, text_rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Rendering the text once before the loop. The surface then never
  changes, whatever key is pressed.
- Centering with `(400, 300)` as the top-left corner:
  `screen.blit(text, (400, 300))` puts the start of the text in the
  center, so the text sits to the right.

## Challenge: Three lives

**Problem.** Dodge three enemies that chase the player; three lives;
the score is the time survived.

**How to think about it.** Write `Enemy` like `Player`: an exact
position `self.x`, `self.y`, a rect, and the methods `update` and
`draw`. Each frame, the enemy compares its center with the player's
center and takes a step of `speed * dt` toward it, on each axis. When
the gap on an axis is one step or less, the enemy does not step on that
axis; otherwise it would pass the center, step back, and shake by a
pixel or two.

The respawn is ask-until-valid again: pick a random place under the text
lines, and if the enemy's rect touches the safe zone around the player,
pick again. The
same method places each enemy at the start, so no enemy starts on the
player either.

**Worked solution.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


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


class Enemy:
    def __init__(self, player_rect):
        self.speed = 100        # pixels per second
        self.rect = pygame.Rect(0, 0, 40, 40)
        self.respawn(player_rect)

    def respawn(self, player_rect):
        # A rect 150 pixels bigger than the player on every side
        safe_zone = player_rect.inflate(300, 300)
        # Pick places until one is outside the safe zone; y starts at 80,
        # under the two text lines
        while True:
            self.x = random.randint(0, WIDTH - self.rect.width)
            self.y = random.randint(80, HEIGHT - self.rect.height)
            self.rect.x = self.x
            self.rect.y = self.y
            if not self.rect.colliderect(safe_zone):
                break

    def update(self, dt, player_rect):
        step = self.speed * dt
        # Step only when the gap is larger than one step, so the enemy
        # does not jump back and forth over the player's center
        gap_x = player_rect.centerx - self.rect.centerx
        gap_y = player_rect.centery - self.rect.centery
        if gap_x > step:
            self.x += step
        elif gap_x < -step:
            self.x -= step
        if gap_y > step:
            self.y += step
        elif gap_y < -step:
            self.y -= step
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)

    def draw(self, surface):
        pygame.draw.rect(surface, (220, 50, 50), self.rect)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Three Lives")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player = Player(380, 280)
enemies = []
for _ in range(3):
    enemies.append(Enemy(player.rect))
lives = 3
survived = 0.0          # seconds
game_over = False

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    if not game_over:
        survived += dt
        keys = pygame.key.get_pressed()
        player.update(dt, keys, screen.get_rect())
        for enemy in enemies:
            enemy.update(dt, player.rect)
            if enemy.rect.colliderect(player.rect):
                lives -= 1
                enemy.respawn(player.rect)
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    for enemy in enemies:
        enemy.draw(screen)
    player.draw(screen)

    score_text = font.render(f"Score: {int(survived)}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    lives_text = font.render(f"Lives: {lives}", True, (255, 200, 200))
    screen.blit(lives_text, (10, 44))

    if game_over:
        over_text = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over_text, over_text.get_rect(center=(WIDTH // 2, HEIGHT // 2)))

    pygame.display.flip()

pygame.quit()
```

The enemies are in a list, and the game loop updates and draws each
one. Several enemies can touch the player in the same frame; each takes
a life. `lives = 0` after the check keeps the display from showing a
negative number in that case.

**Common mistakes.**

- Respawning at a fully random place. An enemy can appear on top of the
  player and take a second life at once.
- Using `elif` for the y step after the x step. The enemy then moves
  only along x until it lines up with the player, and only then along y.
- Adding to `survived` after `game_over`. The score keeps growing on
  the Game Over screen.

## Done?

Next is the [Coin Collector](project-06-coin-collector.html) project,
then [Chapter 36](36-images-sound-and-sprites.html).
