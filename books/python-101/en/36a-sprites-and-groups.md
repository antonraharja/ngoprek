# 36a. Sprites and groups

Every game object so far has been a class with an image or shape, a
rect, and the methods `update` and `draw`. pygame has classes for exactly
this: **sprites** and **groups**. This page uses them, then points to
what comes after this book.

## Sprites

A **sprite** is a game object that has a picture and a position. pygame
has a class for it, `pygame.sprite.Sprite`. Your class becomes a child
class of it (inheritance, Chapter 29), and its `__init__` calls
`super().__init__()` first, then sets two attributes that pygame expects:

- `self.image`: the Surface to draw.
- `self.rect`: where to draw it, and the box used for collisions.

```python
class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))
```

`super().__init__()` runs the `Sprite` setup that lets groups keep track
of the sprite. Without it, adding the sprite to a group stops the
program with `AttributeError: 'Coin' object has no attribute
'_Sprite__g'`, an error message that does not say what is missing.

## Groups

A **group** (`pygame.sprite.Group`) is a container for sprites, like a
list with game methods:

| Code                         | What it does                                          |
|------------------------------|-------------------------------------------------------|
| `coins = pygame.sprite.Group()` | an empty group                                     |
| `coins.add(coin)`            | puts a sprite in the group                            |
| `coins.draw(screen)`         | blits every sprite's `image` at its `rect`            |
| `coins.update(dt)`           | calls `update(dt)` on every sprite in the group       |
| `len(coins)`                 | how many sprites are in the group                     |
| `coin.kill()`                | removes that sprite from every group it is in         |
| `coins.sprites()`            | a list of the sprites, safe to loop over while killing |

With a group, the game loop no longer needs a `for` loop to draw or
update each object, and removing an object is one call, `kill()`. That
replaces building a new list without the removed items.

## Collisions with groups

```python
caught = pygame.sprite.spritecollide(player, coins, True)
```

`spritecollide(sprite, group, dokill)` returns a list of the sprites in
`group` whose rects touch `sprite.rect`. With `True` as the third
argument, it also removes them from the group. With `False`, they stay.

## Example: falling coins

`exercises/36/04-falling-coins.py` drops coins from the top of the
window. The player catches them at the bottom with the arrow keys; each
catch scores a point and plays a sound. A coin that falls out of the
window removes itself with `kill()`.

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
        if self.rect.top > HEIGHT:
            self.kill()                 # fell out of the window: remove it


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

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

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    text = font.render(f"Score: {score}   Coins falling: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()

pygame.quit()
```

Run it:

```bash
python exercises/36/04-falling-coins.py
```

How it works:

- `Player` and `FallingCoin` are both `Sprite` child classes. Each one
  keeps an exact position with decimals (`self.x` or `self.y`) and
  copies it into its rect, as in Chapter 34a.
- `coins.update(dt)` calls `update(dt)` on every coin. `player.update`
  is called directly, because it also needs `keys`.
- `players = pygame.sprite.Group(player)` is a group with one sprite in
  it, so the player is drawn with `players.draw(screen)` like the coins.
- `spawn_timer` counts down with `dt`. When it reaches 0, a new coin is
  added and the timer starts again at 0.6 seconds.
- `len(coins)` on screen shows that coins really leave the group: the
  number stays small however long you play.

::: try-this
In `exercises/36/04-falling-coins.py`, change `spawn_timer = 0.6` to
`0.2` and the coin speed to `random.randint(300, 500)`. Then change
`spritecollide(player, coins, True)` to `False` and watch the score
when you catch a coin. Put the values back when you are done.
:::

## Where next

You have the tools every pygame game uses: the game loop, events,
`Rect`, delta time, classes, text, images, sound, states, sprites and
groups. Bigger games use more of the same.

The documentation describes every function and class:

- pygame-ce (what Windows readers installed): <https://pyga.me/docs/>
- pygame (Ubuntu's `python3-pygame`): <https://www.pygame.org/docs/>

The two are almost the same. If a function from the pygame-ce
documentation is missing on Ubuntu, it is new in pygame-ce; check the
pygame documentation for what to use there. Code in this book uses only
what both have. For example, pygame-ce has `pygame.FRect`, a rect that
keeps decimals, but pygame 2.6 does not, so this book copies exact
positions into a `Rect` instead.

Ideas for your own games, roughly from easy to hard:

- **Catch and dodge.** Falling coins and falling rocks; rocks cost a life.
- **Snake.** The snake is a list of rects on a grid. It grows by one
  square for each piece of food.
- **Breakout.** A ball bounces off a paddle and breaks a wall of bricks;
  the bricks are a group, and `spritecollide` with `True` removes them.
- **Shooter.** The player fires bullets (a group) at enemies (another
  group). `pygame.sprite.groupcollide` checks one group against another.
- **Platformer.** Gravity adds to the player's speed in every frame;
  the player stands on platforms and jumps with `KEYDOWN`.

Start small, run the program after each step, and add one thing at a
time, the way the projects in this book did.

## Homework

::: homework
### Problem 1: Coin sprites

Open `exercises/36/homework/04-coin-sprites.py`. Write a `Coin` class
that is a `pygame.sprite.Sprite`. Put 10 coins at random places in a
group, draw the group, and show `Coins: N` with `len()`.

### Problem 2: Click the coins

Open `exercises/36/homework/05-click-coins.py`. A left click on a coin
removes it with `kill()` and plays `coin.wav`. When no coin is left, show
`All gone!` in the center.

### Challenge: Missed coins

Open `exercises/36/homework/06-missed-coins.py`, a copy of the falling
coins example. The player has 3 lives. Each coin that falls out of the
bottom costs a life. Show `Lives: N`. At 0 lives, the game stops and
shows `Game Over`.
:::

Stuck or finished? Open the
[homework solutions page](36a-sprites-and-groups-solutions.html).

The book's last project is
[Collect-All-Coins](project-06a-collect-all-coins.html). It uses
sprites, pictures, a sound, game states and delta time together.
