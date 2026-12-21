# 36. Images, sound and game states

Squares and circles are enough to make a game work. This chapter makes
it look and sound like one: pictures from files, sound effects, and
screens such as a title and a game over. Chapter 36a adds pygame's
sprite classes.

## Pictures from files

A picture file is loaded into a Surface, the same kind of object as
`screen` and as rendered text. Then you blit it like text.

The folder `exercises/36/` has three small files for this chapter:
`player.png` (40x40 pixels), `coin.png` (30x30) and `coin.wav` (a short
sound). If you unzipped `python-101-files.zip` in Chapter 6, they are
already in your working folder. You can also make your own pictures in
any paint program and save them as PNG; keep them small, about 40x40
pixels, like the player.

```python
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
```

- `pygame.image.load(path)` reads the file and returns a Surface.
- `.convert_alpha()` returns a copy in the window's pixel format, which
  is much faster to blit, and keeps the transparent parts of the
  picture: the corners around the round coin are see-through, not black.
  It only works after `pygame.display.set_mode`, so load pictures after
  the window is open.

Load each picture **once**, before the game loop, like a font. Reading a
file 60 times per second is slow.

### Where pygame looks for the file

The path `"exercises/36/coin.png"` is relative to the folder the
terminal is in, not to the folder of the `.py` file. This book runs
everything from the working folder, so the path starts with
`exercises/`. Run from anywhere else, the file is not found. Started from
inside the `exercises` folder, the program stops like this:

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/36/01-images.py", line 43, in <module>
    player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
                   ~~~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^
FileNotFoundError: No file 'exercises/36/player.png' found in working directory '/home/keiko/Workspace/Python/exercises'.
```

The last line says which folder pygame looked in. Open the terminal in
the working folder (in VS Code, open the working folder with
**File → Open Folder...**) and run the command from there. Paths use `/`
on both Windows and Ubuntu.

### Drawing a picture

`blit` draws a picture with its top-left corner at a position. To place
it by its center, or to test collisions, use the picture's rect:

```python
coin_rect = coin_image.get_rect(center=(400, 300))
screen.blit(coin_image, coin_rect)
```

`exercises/36/01-images.py` draws two coins and a player picture that
the arrow keys move. Its `Player` class is the one from Chapter 34a,
with a picture in place of the colored square:

```python
import pygame


class Player:
    def __init__(self, image, x, y):
        self.image = image
        self.rect = image.get_rect(center=(x, y))
        self.x = self.rect.x    # exact position, can have decimals
        self.y = self.rect.y
        self.speed = 300        # pixels per second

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
        surface.blit(self.image, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Images")
clock = pygame.time.Clock()

# Load after set_mode: convert_alpha needs the window to exist
player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()

player = Player(player_image, 400, 300)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    screen.blit(coin_image, (100, 100))
    screen.blit(coin_image, (200, 100))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
```

Run it:

```bash
python exercises/36/01-images.py
```

The rect comes from `image.get_rect(...)`, so it has the picture's size
(40x40) and collisions match what the player sees.

## Sound

`pygame.mixer` plays sound. `pygame.init()` starts it. A sound file is
loaded once into a `Sound` object, and `.play()` plays it. The program
does not wait: the sound plays while the game loop goes on, and several
sounds can play at the same time.

This is `exercises/36/02-sound.py`:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((400, 300))
pygame.display.set_caption("Sound")
clock = pygame.time.Clock()

coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                coin_sound.play()

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it and press Space:

```bash
python exercises/36/02-sound.py
```

WAV and OGG files work on both pygame versions; use them for sound
effects. If the computer has no working sound device, `pygame.init()`
cannot start the mixer, and creating the `Sound` stops the program with
`pygame.error: mixer not initialized`.

## Game states

A real game has more than one screen: a title, the game itself, a game
over screen. Each one is a **state**. Keep the current state in a
variable, as a string, and let it decide what the events do, what is
updated, and what is drawn:

```flowchart
N t oval 0 1 "title"
N p oval 1 1 "play"
N g oval 2 1 "game_over"
E t p label=Space
E p g label=time_up
E g t label=Space route=back
```

`exercises/36/03-game-states.py` is a small game with these three
states. During play, each press of the spacebar scores a point, for
5 seconds.

```python
import pygame

WIDTH = 800
HEIGHT = 600
ROUND_TIME = 5          # seconds


def draw_centered(surface, font, text, y):
    image = font.render(text, True, (255, 255, 255))
    surface.blit(image, image.get_rect(center=(WIDTH // 2, y)))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Game states")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 48)

state = "title"
score = 0
time_left = 0.0

running = True
while running:
    dt = clock.tick(60) / 1000

    # 1. Events: what a key does depends on the state
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN and event.key == pygame.K_SPACE:
            if state == "title":
                score = 0
                time_left = ROUND_TIME
                state = "play"
            elif state == "play":
                score += 1
            elif state == "game_over":
                state = "title"

    # 2. Update: only the play state changes anything
    if state == "play":
        time_left -= dt
        if time_left <= 0:
            state = "game_over"

    # 3. Draw: each state has its own screen
    screen.fill((20, 20, 40))
    if state == "title":
        draw_centered(screen, font, "Space Race", 250)
        draw_centered(screen, font, "Press Space to start", 330)
    elif state == "play":
        draw_centered(screen, font, f"Press Space! Score: {score}", 250)
        draw_centered(screen, font, f"Time: {time_left:.1f}", 330)
    elif state == "game_over":
        draw_centered(screen, font, f"Game over. Score: {score}", 250)
        draw_centered(screen, font, "Press Space for the title", 330)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

Run it:

```bash
python exercises/36/03-game-states.py
```

How it works:

- One game loop runs the whole time. A change of state is one
  assignment, such as `state = "play"`. The loop keeps reading events in
  every state, so the X button always works.
- Starting a round sets the round's values (`score`, `time_left`) before
  `state = "play"`. A new round starts clean, without restarting the
  program.
- `draw_centered` is a small function that renders a line of text and
  blits it centered at a height `y`. Six lines of text use it.
- `{time_left:.1f}` shows the time with one decimal (Chapter 12).

::: try-this
In `exercises/36/03-game-states.py`, change `ROUND_TIME = 5` to
`ROUND_TIME = 10` and play a round.
:::

::: try-this
In the same file, make Escape on the title screen end the program, and
only there.
:::

## Homework

::: homework
### Problem 1: A row of coins

Open `exercises/36/homework/01-coin-row.py`. Load `coin.png` once. Draw
it 10 times in a row near the top of the window, with 10 pixels between
the coins. Use `coin_image.get_width()` to work out the step.

### Problem 2: Click sound and coins

Open `exercises/36/homework/02-click-sound.py`. Each left click plays
`coin.wav` and leaves a coin centered where the mouse was. Keep the
click positions in a list and draw a coin at each one.

### Challenge: Pause

Open `exercises/36/homework/03-pause.py`, a copy of the game states
example. Add a state `"paused"`: during play, P pauses; while paused, P
goes back to play. While paused, the time does not go down, Space does
not score, and the screen shows `Paused` and `Press P to go on`.
:::

Stuck or finished? Open the
[homework solutions page](36-images-sound-and-sprites-solutions.html).

Then continue with [Chapter 36a](36a-sprites-and-groups.html): sprites
and groups.
