# 36. Images, sound and game states: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/36/homework/solutions/01-coin-row.py
```

The pictures and the sound are loaded with paths that start with
`exercises/36/`, so the command must run in the working folder.

## Try this: Escape only on the title screen

**How to think about it.** A key's meaning depends on the state, as
with Space. Add a second `KEYDOWN` check for Escape in the event loop,
and end the program only when `state == "title"`. In the other states
the check matches nothing, so Escape does nothing.

**One possible answer** for the event step:

```python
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
        if event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE:
            if state == "title":
                running = False
```

**Common mistakes.**

- Putting the Escape check inside the Space check. `event.key` cannot
  be both keys, so the code never runs.
- Writing `pygame.quit()` in the Escape check. The loop then keeps
  running and the next draw fails; set `running = False` and let the
  loop end.

## Problem 1: A row of coins

**Problem.** Draw the coin picture 10 times in a row, 10 pixels apart.

**How to think about it.** Each coin starts one coin width plus 10
pixels to the right of the previous one. Work out that step once from
`get_width()`; then coin number `i` is at `x = 20 + i * step`, with
`i` from 0 to 9.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Coin row")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
step = coin_image.get_width() + 10

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    for i in range(10):
        screen.blit(coin_image, (20 + i * step, 20))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Loading the picture inside the `for` loop or the game loop. It works,
  but reads the file up to 600 times per second.
- Writing the step as 40 by hand. If you replace `coin.png` with a
  bigger picture, the coins overlap.

## Problem 2: Click sound and coins

**Problem.** Each left click plays a sound and leaves a coin where the
mouse was.

**How to think about it.** The clicks happen in the event loop, but the
coins must be drawn in every frame. So the event loop stores each
position in a list, and the draw step goes through the list.
`get_rect(center=pos)` centers each coin on its click.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click sound and coins")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
positions = []

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            coin_sound.play()
            positions.append(event.pos)

    screen.fill((30, 30, 30))
    for pos in positions:
        screen.blit(coin_image, coin_image.get_rect(center=pos))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Blitting the coin in the event loop. It shows for one frame only;
  the next `screen.fill` erases it.
- `screen.blit(coin_image, pos)`. That puts the coin's top-left corner
  on the click, so it sits below and to the right of the mouse.

## Challenge: Pause

**Problem.** P switches between play and a new state, paused.

**How to think about it.** Add the new state in the three places a state
matters: the events (P in play goes to paused, P in paused goes to
play), the update (nothing; the time only goes down in the play state,
so it already stops), and the draw step (a paused screen). Space in the
paused state matches none of the `if` branches, so it does nothing.

**Worked solution.**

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
        if event.type == pygame.KEYDOWN and event.key == pygame.K_p:
            if state == "play":
                state = "paused"
            elif state == "paused":
                state = "play"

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
    elif state == "paused":
        draw_centered(screen, font, "Paused", 250)
        draw_centered(screen, font, "Press P to go on", 330)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

**Common mistakes.**

- Writing the P check with two separate `if`s: `if state == "play":
  state = "paused"` followed by `if state == "paused": state = "play"`.
  The second `if` sees the new state at once and switches back, so the
  game never pauses. Use `elif`.
- Setting `time_left = ROUND_TIME` when leaving the pause. The round
  then starts over instead of going on.

## Done?

Continue with [Chapter 36a](36a-sprites-and-groups.html).
