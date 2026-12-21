# 33. Events and input: Homework solutions

Run a solution from your working folder with the path from its
`Run with:` line, for example:

```bash
python exercises/33/homework/solutions/01-key-reporter.py
```

Click the window before pressing keys, so the keys go to the game and
not to the terminal.

## Problem 1: Key reporter

**Problem.** In every frame, print which of the arrow keys and Space are
held; print `no key` when none of them is.

**How to think about it.** Check `pygame.key.get_pressed()` for each
of the five keys. Collect the names of the held keys in a list; an empty
list means none of them is held. `", ".join(held)` (Chapter 22a) turns
the list into one string with a comma between the names.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key Reporter")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    held = []
    if keys[pygame.K_LEFT]:
        held.append("left")
    if keys[pygame.K_RIGHT]:
        held.append("right")
    if keys[pygame.K_UP]:
        held.append("up")
    if keys[pygame.K_DOWN]:
        held.append("down")
    if keys[pygame.K_SPACE]:
        held.append("space")

    if held:
        print(", ".join(held))
    else:
        print("no key")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(10)   # slow tick so terminal output is readable

pygame.quit()
```

`clock.tick(10)` slows the loop to 10 frames per second, so the terminal
gets 10 lines per second instead of 60.

Holding the left arrow and Space for a moment, then letting go, prints
this.

Output:

```text
no key
left, space
left, space
left, space
no key
```

**Common mistakes.**

- Using the `KEYDOWN` event instead of `get_pressed`. `KEYDOWN` happens
  once per press; `get_pressed` gives the held keys in every frame.
- Using `elif` between the key checks. Then only the first held key is
  found, and `left, space` can never be printed.

## Problem 2: Click counter

**Problem.** Count left clicks and print the count each time it goes up.

**How to think about it.** A counter variable starts at 0. On
`MOUSEBUTTONDOWN` with `event.button == 1`, add 1 and print.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click Counter")
clock = pygame.time.Clock()

clicks = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                clicks += 1
                print(f"clicks: {clicks}")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Three left clicks print this.

Output:

```text
clicks: 1
clicks: 2
clicks: 3
```

**Common mistakes.**

- Leaving out the `event.button == 1` check. A right click and a turn of
  the wheel also create `MOUSEBUTTONDOWN`, and would count.
- Putting the check outside the `for event` loop. `event` still holds
  the last event from an earlier frame, so after one click the count
  goes up in every frame until another event arrives (and a click
  followed by a mouse move in the same frame is missed).

## Problem 3: Arrow mover

**Problem.** A circle that moves with the arrow keys; Escape ends the
program; print `moved` in each frame in which the circle moves.

**How to think about it.** Use `get_pressed` for movement. A flag
variable `moving` starts each frame as `False`; every arrow check that
moves the circle sets it to `True`. After the checks, the flag says
whether to print (the flag pattern from Chapter 20).

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Arrow Mover")
clock = pygame.time.Clock()

cx, cy = 400, 300
speed = 4

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    keys = pygame.key.get_pressed()
    moving = False
    if keys[pygame.K_LEFT]:
        cx -= speed
        moving = True
    if keys[pygame.K_RIGHT]:
        cx += speed
        moving = True
    if keys[pygame.K_UP]:
        cy -= speed
        moving = True
    if keys[pygame.K_DOWN]:
        cy += speed
        moving = True

    if moving:
        print("moved")

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 100, 100), (cx, cy), 30)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Common mistakes.**

- Checking Escape with `get_pressed`. It works, but quitting is a
  one-shot action, and `KEYDOWN` is the pattern for those.
- Setting `moving = False` once before the loop instead of in every
  frame. After the first move it stays `True`, and `moved` prints
  forever.

## Challenge: Mouse follower

**Problem.** Draw a circle that follows the mouse. Change its color
while the left button is held.

**How to think about it.** Track a boolean `button_held`. Set it to
`True` on `MOUSEBUTTONDOWN` and back to `False` on `MOUSEBUTTONUP`. Use
it to choose the color. `A if condition else B` is the conditional
expression from Chapter 17.

**Worked solution.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse Follower")
clock = pygame.time.Clock()

button_held = False

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                button_held = True
        if event.type == pygame.MOUSEBUTTONUP:
            if event.button == 1:
                button_held = False

    mx, my = pygame.mouse.get_pos()
    color = (255, 255, 0) if button_held else (200, 200, 200)

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, color, (mx, my), 15)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

`pygame.mouse.get_pos()` gives the mouse position at this moment, so
the circle is drawn where the mouse is in every frame.

**Common mistakes.**

- Leaving out the `event.button == 1` checks. A right click, or a turn
  of the wheel, would then change the color too.
- Drawing the circle before `screen.fill`. The fill paints over it and
  nothing shows.

## Done?

[Chapter 34](34-moving-things.html) makes objects move on their own, keeps them inside the
window, and checks when two of them touch.
