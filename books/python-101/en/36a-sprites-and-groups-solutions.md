# 36a. Sprites and groups: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/36/homework/solutions/04-coin-sprites.py
```

## Problem 1: Coin sprites

**Problem.** A `Coin` sprite class, 10 coins in a group, and a count on
screen.

**How to think about it.** A sprite needs only `super().__init__()`,
`self.image` and `self.rect`; this coin does not move, so it needs no
`update`. The group does the drawing. `for _ in range(10)` repeats ten
times (`_`, Chapter 18).

**Worked solution.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Coin sprites")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coins = pygame.sprite.Group()
for _ in range(10):
    x = random.randint(20, WIDTH - 20)
    y = random.randint(60, HEIGHT - 20)
    coins.add(Coin(coin_image, x, y))

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

The random positions keep the coin centers at least 20 pixels from the
edges, and below the text line.

**Common mistakes.**

- Leaving out `super().__init__()`. `coins.add(...)` then stops with
  `AttributeError: 'Coin' object has no attribute '_Sprite__g'`.
- Naming the picture attribute `self.picture` or the rect `self.box`.
  `Group.draw` looks for `image` and `rect` exactly.

## Problem 2: Click the coins

**Problem.** A click on a coin removes it and plays a sound.

**How to think about it.** On a left click, go through the coins and
ask each one's rect whether it contains the click with
`collidepoint`. A coin that does is removed with `kill()`. Loop over
`coins.sprites()`, a list copy, so removing sprites does not disturb the
loop. When `len(coins)` is 0, every coin is gone.

**Worked solution.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
coins = pygame.sprite.Group()
for _ in range(10):
    x = random.randint(20, WIDTH - 20)
    y = random.randint(60, HEIGHT - 20)
    coins.add(Coin(coin_image, x, y))

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            # sprites() gives a list copy, so kill() inside the loop is safe
            for coin in coins.sprites():
                if coin.rect.collidepoint(event.pos):
                    coin.kill()
                    coin_sound.play()

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if len(coins) == 0:
        done = font.render("All gone!", True, (255, 220, 0))
        screen.blit(done, done.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Using `spritecollide` with the mouse. It needs a sprite with a rect,
  not a point. `collidepoint` is the check for a point.
- Calling `coins.remove(coin)` and expecting the coin to be gone from
  other groups as well. `kill()` removes it from every group.

## Challenge: Missed coins

**Problem.** Coins that fall out cost a life; three lives, then Game
Over.

**How to think about it.** In the example, a coin that falls out calls
`kill()` in its own `update`, and the game loop never learns about it.
Move that check to the game loop: after `coins.update(dt)`, go through
`coins.sprites()`, and for each coin whose top is below the window,
kill it and take a life. The `game_over` flag from Chapter 35 stops
spawning and moving.

**Worked solution.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(midbottom=(WIDTH // 2, HEIGHT - 10))
        self.x = self.rect.x    # exact position, can have decimals
        self.speed = 400        # pixels per second

    def update(self, dt, keys):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        # Stay inside the window
        if self.x < 0:
            self.x = 0
        if self.x > WIDTH - self.rect.width:
            self.x = WIDTH - self.rect.width
        self.rect.x = round(self.x)


class FallingCoin(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect()
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.bottom = 0            # start just above the window
        self.y = self.rect.y
        self.speed = random.randint(100, 250)

    def update(self, dt):
        self.y += self.speed * dt
        self.rect.y = round(self.y)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
lives = 3
game_over = False
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if not game_over:
        # A new coin every 0.6 seconds
        spawn_timer -= dt
        if spawn_timer <= 0:
            coins.add(FallingCoin(coin_image))
            spawn_timer = 0.6

        keys = pygame.key.get_pressed()
        player.update(dt, keys)
        coins.update(dt)

        # Coins that touch the player: removed from the group, one point each
        caught = pygame.sprite.spritecollide(player, coins, True)
        for coin in caught:
            score += 1
            coin_sound.play()

        # Coins that fell out of the window: removed, one life each
        for coin in coins.sprites():
            if coin.rect.top > HEIGHT:
                coin.kill()
                lives -= 1
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    text = font.render(f"Score: {score}   Lives: {lives}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if game_over:
        over = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over, over.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()

pygame.quit()
```

**Common mistakes.**

- Taking the life in `FallingCoin.update`. Assigning to `lives` inside
  the method creates a new local variable (Chapter 21a), so the game's
  `lives` stays the same. A sprite should not need to know about the
  game's lives anyway.
- Checking `coin.rect.bottom > HEIGHT`. The coin is still almost
  completely visible at that point; `rect.top > HEIGHT` means it is completely gone.

## Done?

The last project is
[Collect-All-Coins](project-06a-collect-all-coins.html).
