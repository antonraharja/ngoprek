# 33. Events and input

A game that ignores the keyboard and mouse is just a moving picture. This
chapter shows how pygame collects input and how your program reacts to
it.

## The event queue

Every time something happens (a key press, a mouse click, the player
closing the window), pygame stores an **event** in a waiting line called
the **event queue**. In each frame, `pygame.event.get()` takes every
waiting event out of the queue and returns them as a list. You loop
through the list and check each event's `.type` attribute:

```python
for event in pygame.event.get():
    if event.type == pygame.QUIT:
        running = False
```

Call `pygame.event.get()` once in every frame. A program that stops
reading events also stops answering the operating system: the X button
does nothing, Windows adds **(Not Responding)** to the title bar, and
Ubuntu shows a dialog saying the program is not responding. A long inner
`while` loop or an `input()` call inside the game loop causes this.

## Keyboard events: KEYDOWN and KEYUP

`pygame.KEYDOWN` happens **once** when a key goes down. `pygame.KEYUP`
happens **once** when the key is released. For both, `event.key` says
which key it was. `event.key` is a number, and for some keys a very
large one (the left arrow is `1073741904`), so print it with
`pygame.key.name(event.key)`, which gives a readable name such as
`left` or `space`.

This is `exercises/33/02-key-events.py`:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            print(f"pressed: {pygame.key.name(event.key)}")
            if event.key == pygame.K_SPACE:
                print("jump")
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.KEYUP:
            print(f"released: {pygame.key.name(event.key)}")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/33/02-key-events.py
```

Click the window so it gets the keyboard, then press and release the
left arrow, the spacebar, and the A key, then press Escape. The window
must be the active window: key presses go to whichever window is active,
and the terminal is a different window.

Output:

```text
pressed: left
released: left
pressed: space
jump
released: space
pressed: a
released: a
pressed: escape
```

To check for a particular key, compare `event.key` with a named
constant:

| Constant          | Key         |
|-------------------|-------------|
| `pygame.K_LEFT`   | Left arrow  |
| `pygame.K_RIGHT`  | Right arrow |
| `pygame.K_UP`     | Up arrow    |
| `pygame.K_DOWN`   | Down arrow  |
| `pygame.K_SPACE`  | Spacebar    |
| `pygame.K_RETURN` | Enter       |
| `pygame.K_ESCAPE` | Escape      |
| `pygame.K_a`      | A key       |
| `pygame.K_z`      | Z key       |
| `pygame.K_0`      | 0 key       |
| `pygame.K_9`      | 9 key       |

Letter constants are lowercase: `pygame.K_a` through `pygame.K_z`.

::: try-this
Open `exercises/33/01-print-key.py`. In the event loop, add a `KEYDOWN`
handler that prints both the name and the number:
`f"pressed: {pygame.key.name(event.key)} {event.key}"`. Run it and
press a few letters and the arrow keys. Then hold one key down for two
seconds: how many lines does it print?
:::

`KEYDOWN` happens once per press. It does not repeat while the key is
held. That fits one-shot actions such as jumping, firing, or opening a
menu. In the example, `print("jump")` stands in for the code a real game
would run.

## Held keys: `pygame.key.get_pressed()`

For movement, one event per press is not enough. A character should keep
moving while the player holds a key. `pygame.key.get_pressed()` tells you
which keys are down *right now*:

```python
keys = pygame.key.get_pressed()
if keys[pygame.K_LEFT]:
    x -= 5
if keys[pygame.K_RIGHT]:
    x += 5
```

`keys[pygame.K_LEFT]` is `True` while the left arrow is held and `False`
otherwise. Call `get_pressed()` once per frame in the update step, after
the `for event` loop, not inside it. Because it is checked every frame,
the movement is smooth.

::: note
**KEYDOWN or get_pressed?**

- `KEYDOWN`: actions that happen exactly once per press (jump, fire,
  pause).
- `get_pressed`: actions that repeat in every frame while the key is
  held (walk, steer, speed up).
:::

## Mouse events

`pygame.MOUSEBUTTONDOWN` happens when a mouse button goes down, and
`pygame.MOUSEBUTTONUP` when it is released. Both have two attributes:

- `event.pos`: an `(x, y)` tuple, where the mouse was.
- `event.button`: which button. `1` is left, `2` is middle (pressing the
  wheel down), `3` is right. Turning the wheel also creates button
  events: `4` for up and `5` for down.

To read where the mouse is at any moment, not only on a click:

```python
mx, my = pygame.mouse.get_pos()
```

This is `exercises/33/03-mouse-events.py`. It prints every button press
and draws a yellow dot that follows the mouse:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            print(f"button {event.button} at {event.pos}")

    # Draw a small circle where the mouse is now
    mx, my = pygame.mouse.get_pos()
    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 255, 0), (mx, my), 10)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/33/03-mouse-events.py
```

A left click, a right click and one turn of the wheel up, all at the
same spot, print this.

Output:

```text
button 1 at (412, 230)
button 3 at (412, 230)
button 4 at (412, 230)
```

## Putting input together

`exercises/33/04-input-demo.py` moves a square with the arrow keys,
turns it blue while Space is held, and prints the mouse position on a
left click. Notice the four steps of the game loop from Chapter 31.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Input demo")
clock = pygame.time.Clock()

x = 370
y = 270
size = 60
color = (255, 50, 50)

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                color = (50, 50, 255)   # turn blue on spacebar
        if event.type == pygame.KEYUP:
            if event.key == pygame.K_SPACE:
                color = (255, 50, 50)   # back to red when released
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                print(f"clicked at {event.pos}")

    # 2. Update
    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        x -= 4
    if keys[pygame.K_RIGHT]:
        x += 4
    if keys[pygame.K_UP]:
        y -= 4
    if keys[pygame.K_DOWN]:
        y += 4

    # 3. Draw
    screen.fill((30, 30, 30))
    pygame.draw.rect(screen, color, (x, y, size, size))

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/33/04-input-demo.py
```

One left click prints this.

Output:

```text
clicked at (412, 230)
```

The square can leave the window if you hold an arrow key long enough.
Chapter 34 stops it at the edges.

## Homework

::: homework
### Problem 1: Key reporter

Open `exercises/33/homework/01-key-reporter.py`. In every frame, print
which of these keys are held: the four arrow keys and Space. Use
`pygame.key.get_pressed()`. If none of them is held, print `no key`.
Printing goes to the terminal; text in the window comes in Chapter 35.

### Problem 2: Click counter

Open `exercises/33/homework/02-click-counter.py`. Count how many times
the player left-clicks in the window. Print the count each time it goes
up.

### Problem 3: Arrow mover

Open `exercises/33/homework/03-arrow-mover.py`. A circle starts at the
center. The arrow keys move it while held (`get_pressed`). Pressing
Escape ends the program. Print `moved` in each frame in which the circle
moves.

### Challenge: Mouse follower

Open `exercises/33/homework/04-mouse-follower.py`. Draw a small circle
at the mouse position in every frame, so it follows the mouse. While the
left button is held down, draw it in a different color. Use
`MOUSEBUTTONDOWN` and `MOUSEBUTTONUP` to keep track of whether the
button is held.
:::

Stuck or finished? Open the
[homework solutions page](33-events-and-input-solutions.html).
