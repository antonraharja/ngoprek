# 34. Moving things

Chapters 32 and 33 covered drawing and input. This chapter connects
them: objects that move, stay inside the window, bounce off walls, and
touch each other.

## Position and velocity

To move a shape, keep its position in variables, change them a little
in every frame, and draw the shape at the new position:

```python
x = 100
y = 100
dx = 3
dy = 2

# In the update step of the game loop:
x += dx
y += dy

# In the draw step:
pygame.draw.rect(screen, (255, 100, 0), (x, y, 40, 40))
```

`dx` and `dy` (read "delta x", "delta y": change in x and y) are the
**velocity**: how far the shape moves in one frame. At 60 frames per
second, a `dx` of 3 moves the shape 3 x 60 = 180 pixels per second to
the right. A negative `dx` moves it left.

## pygame.Rect

A rectangle on screen needs four numbers: x, y, width and height. To
know where its right edge or its center is, you add them up by hand. To
know whether two rectangles overlap, you compare all four sides. pygame
does that work for you with **`pygame.Rect`**, an object that holds the
four numbers and works out everything else.

```python
rect = pygame.Rect(100, 200, 60, 60)
```

The arguments are x, y, width and height, as in `pygame.draw.rect`.

| Attribute      | Meaning                                |
|----------------|----------------------------------------|
| `rect.x`       | x of the left edge                     |
| `rect.y`       | y of the top edge                      |
| `rect.width`   | width in pixels                        |
| `rect.height`  | height in pixels                       |
| `rect.left`    | same as `rect.x`                       |
| `rect.top`     | same as `rect.y`                       |
| `rect.right`   | x of the right edge (`x + width`)      |
| `rect.bottom`  | y of the bottom edge (`y + height`)    |
| `rect.centerx` | x of the center                        |
| `rect.centery` | y of the center                        |
| `rect.center`  | `(centerx, centery)` as a tuple        |

You can read all of them and assign to all of them. Assigning to any
one moves the whole rectangle and keeps its size:

```python
rect.x += 3              # move 3 pixels right
rect.right = 800         # move it so its right edge is at 800
rect.center = (400, 300) # move it so its center is at (400, 300)
```

`pygame.draw.rect` accepts a `Rect` in place of the tuple:

```python
pygame.draw.rect(screen, (255, 0, 0), rect)
```

`screen.get_rect()` gives a `Rect` the size of the window:
`Rect(0, 0, 800, 600)` for an 800x600 window.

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

pygame-ce cuts the decimals off, so adding 0.5 twice leaves the rect
where it was. Ubuntu's pygame rounds instead, so its first three numbers
are different, but the decimals are lost there too. A speed of 0.5
pixels per frame never moves a `Rect` at all on Windows.

::: warn
When a position can have decimals, keep it in your own variables, which
keep decimals, and copy it into the `Rect` every frame with
`rect.x = round(x)` and `rect.y = round(y)`. Chapter 34a uses this.
:::

## Staying inside the window

A moving object can leave the window. One way to stop it is to check
each edge and push the rect back:

```python
if rect.left < 0:
    rect.left = 0
if rect.right > 800:
    rect.right = 800
if rect.top < 0:
    rect.top = 0
if rect.bottom > 600:
    rect.bottom = 600
```

`rect.left < 0` means the left edge went past the left side of the
window; `rect.left = 0` puts it back on the edge.

`Rect` has a method that does all four checks: **`clamp_ip`**. It moves
the rect just enough to be inside another rect. (`ip` means "in place":
it changes `rect` itself.) Pass it the window's rect:

```python
rect.clamp_ip(screen.get_rect())
```

## Bouncing off the walls

A ball bounces by changing direction when it reaches a wall. Moving
right means a positive `dx`; moving left, a negative one.

```python
if rect.left < 0:
    rect.left = 0
    dx = abs(dx)     # go right
if rect.right > 800:
    rect.right = 800
    dx = -abs(dx)    # go left
if rect.top < 0:
    rect.top = 0
    dy = abs(dy)     # go down
if rect.bottom > 600:
    rect.bottom = 600
    dy = -abs(dy)    # go up
```

`abs(n)` gives `n` without its minus sign: `abs(-3)` and `abs(3)` are
both `3`. So `abs(dx)` is always the "go right" speed and `-abs(dx)`
always the "go left" speed.

Two details make the bounce reliable. The ball is put back on the edge,
so it is never drawn half outside. And the new direction is set, not
flipped. A plain `dx = -dx` can get stuck: if the ball is still past the
wall on the next frame, it flips again, back toward the wall, and the
ball shakes at the edge.

## Collision: `colliderect`

`a.colliderect(b)` is `True` when rects `a` and `b` overlap:

```python
player = pygame.Rect(100, 100, 50, 50)
coin = pygame.Rect(120, 110, 30, 30)

if player.colliderect(coin):
    print("collected!")
```

Use it to find out when the player touches a coin, an enemy, or a wall.

## Full example: a square that stays in the window

`exercises/34/03-touch-block.py` moves a square with the arrow keys,
keeps it inside the window, and turns it red while it touches a gray
block.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Touch the block")
clock = pygame.time.Clock()

player = pygame.Rect(100, 270, 60, 60)
block = pygame.Rect(500, 200, 120, 200)
speed = 4

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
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

    if player.colliderect(block):
        color = (255, 60, 60)
    else:
        color = (80, 160, 255)

    # 3. Draw
    screen.fill((30, 30, 30))
    pygame.draw.rect(screen, (120, 120, 120), block)
    pygame.draw.rect(screen, color, player)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/34/03-touch-block.py
```

The square can move over the block; nothing stops it there. It turns
red while the two overlap.

::: try-this
Open `exercises/34/01-bouncing-ball.py`. Make a ball bounce around the
window on its own. Keep a `pygame.Rect` of 40x40 for the ball and start
with `dx = 3` and `dy = 2`. In every frame, add `dx` and `dy` to the
rect's position, then use the bounce pattern from this chapter. Draw the
ball with `pygame.draw.circle(screen, color, ball.center, 20)`.
:::

## Homework

::: homework
### Problem 1: Clamped mover

Open `exercises/34/homework/01-clamped-mover.py`. A square moves with
the arrow keys. It must never leave the window. First write the four
`if` checks, run it, then replace them with `clamp_ip` and check that it
behaves the same.

### Problem 2: Two balls

Open `exercises/34/homework/02-two-balls.py`. Two balls start at
different positions with different velocities. Both bounce off all four
walls on their own. Each ball has a different color. The balls are
circles stored as a center and a radius, not as `Rect`s.

### Problem 3: Follow the mouse

Open `exercises/34/homework/03-follow-mouse.py`. A square moves toward
the mouse position. It does not jump to the mouse; it moves at most
`speed` pixels per frame along x and at most `speed` along y, and it
stops when it gets there. Hint: work out the difference between the
mouse position and the square's center, first for x, then for y.

### Challenge: Collect a target

Open `exercises/34/homework/04-collect-target.py`. A player square moves
with the arrow keys and stays in the window. A target is drawn somewhere
in the window. When the player's rect overlaps the target's rect, print
`collected!` and move the target to a new random position. The new
position must not overlap the player, or the target would be collected
again at once.
:::

Stuck or finished? Open the
[homework solutions page](34-moving-things-solutions.html).

Then continue with [Chapter 34a](34a-delta-time-and-a-player-class.html):
moving at the same speed on every computer, and a `Player` class.
