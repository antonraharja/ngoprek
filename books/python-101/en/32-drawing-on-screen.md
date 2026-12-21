# 32. Drawing on screen

With a window open and a game loop running, the next step is putting
something visible on the screen. pygame has drawing functions for
rectangles, circles, lines, and polygons. All of them follow the same
pattern: tell pygame *which surface* to draw on, *what color* to use,
and *where* to put it.

::: note
pygame and this book use the US spelling **color**, both in names such
as `color` and in the text. Write `color` in your code too.
:::

## The coordinate system

In pygame, `(0, 0)` is the **top-left corner** of the window. x grows to
the right and y grows **downward**. In math class, y grows upward; on
screens it is the other way around.

```text
(0,0) ──────────────────► x
  │
  │
  │
  ▼
  y
```

For an 800x600 window:

- Top-left corner: `(0, 0)`
- Top-right corner: `(799, 0)`
- Bottom-left corner: `(0, 599)`
- Bottom-right corner: `(799, 599)`
- Center: `(400, 300)`

The last pixel is 799, not 800, because counting starts at 0, the same
way list positions do.

## Colors as RGB tuples

Every color in pygame is a tuple of three whole numbers:
`(red, green, blue)`. Each number goes from 0 (none) to 255 (full). The
screen mixes light, so all three at 255 is white.

| Color     | Tuple             |
|-----------|-------------------|
| Black     | `(0, 0, 0)`       |
| White     | `(255, 255, 255)` |
| Red       | `(255, 0, 0)`     |
| Green     | `(0, 255, 0)`     |
| Blue      | `(0, 0, 255)`     |
| Yellow    | `(255, 255, 0)`   |
| Cyan      | `(0, 255, 255)`   |
| Magenta   | `(255, 0, 255)`   |
| Orange    | `(255, 165, 0)`   |
| Dark gray | `(64, 64, 64)`    |

Mix the numbers to get any color. `(200, 100, 50)` is a brownish orange;
`(30, 30, 80)` is a dark navy.

Store colors in variables near the top of the file so you do not repeat
the tuple everywhere. Names in capital letters are a Python habit for
values that never change:

```python
RED = (255, 0, 0)
GREEN = (0, 200, 0)
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)
SKY = (135, 206, 235)
```

## Drawing functions

All drawing functions are in `pygame.draw`. Call them inside the game
loop, **after** `screen.fill(...)` (which erases the previous frame) and
**before** `pygame.display.flip()` (which shows the frame).

Each function below is shown first as a **Form**: the shape of the call,
with names standing for the values you fill in. A Form is not code to
copy. The example after it is.

### Rectangle

Form:

```text
pygame.draw.rect(surface, color, (x, y, width, height), thickness)
```

- `x`, `y`: the top-left corner of the rectangle.
- `width`, `height`: the size in pixels.
- `thickness` is optional. Leave it out (or use `0`) for a filled
  rectangle; a positive number draws only the outline, that many pixels
  thick. pygame calls this argument `width`; this book says thickness so
  it is not confused with the rectangle's width. Pass it by position.

```python
pygame.draw.rect(screen, (255, 0, 0), (100, 150, 200, 80))
pygame.draw.rect(screen, (255, 255, 255), (100, 150, 200, 80), 3)
```

The first line draws a red filled rectangle with its top-left corner at
`(100, 150)`, 200 pixels wide and 80 pixels tall. The second draws a
white outline, 3 pixels thick, around the same rectangle.

### Circle

Form:

```text
pygame.draw.circle(surface, color, (center_x, center_y), radius, thickness)
```

- `center_x`, `center_y`: the center of the circle.
- `radius`: the distance from the center to the edge, in pixels.
- `thickness`: optional, as for rectangles.

```python
pygame.draw.circle(screen, (255, 255, 0), (400, 300), 50)
```

Draws a yellow filled circle centered at `(400, 300)` with radius 50.

### Line

Form:

```text
pygame.draw.line(surface, color, (x1, y1), (x2, y2), thickness)
```

```python
pygame.draw.line(screen, (255, 255, 255), (0, 0), (799, 599), 2)
```

Draws a white line from the top-left corner to the bottom-right corner,
2 pixels thick. For a line, `thickness` is the line width; leave it out
for a 1-pixel line.

### Polygon

Form:

```text
pygame.draw.polygon(surface, color, [(x1, y1), (x2, y2), (x3, y3)])
```

Takes a list of corner points (as many as you like) and draws a filled
shape that connects them in order, then back to the first. Three points
make a triangle:

```python
pygame.draw.polygon(screen, (200, 100, 50), [(400, 100), (300, 250), (500, 250)])
```

This draws a triangle pointing upward.

## Drawing order matters

pygame draws shapes in the order you call the functions. A shape drawn
later appears **on top of** a shape drawn earlier, the way paint covers
paint.

```python
screen.fill((0, 0, 0))

# Draw the background rectangle first
pygame.draw.rect(screen, (0, 100, 200), (50, 50, 300, 200))

# Draw the circle on top of it
pygame.draw.circle(screen, (255, 255, 0), (200, 150), 60)
```

The yellow circle is on top of the blue rectangle. Swap the two calls
and the rectangle covers part of the circle.

## Using variables for position and size

Numbers typed directly into draw calls are hard to change later. Store
position and size in variables instead:

```python
x = 100
y = 200
width = 60
height = 60
color = (255, 0, 0)

pygame.draw.rect(screen, color, (x, y, width, height))
```

Now you can move the square by changing `x` and `y`. Chapter 34 changes
these variables every frame to make things move.

## A complete drawing example

This is `exercises/32/02-landscape.py`: sky, ground, a tree and the sun.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Landscape")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
TRUNK = (110, 70, 30)
LEAVES = (20, 100, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Clear
    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # Tree: trunk first, then the leaves on top
    pygame.draw.rect(screen, TRUNK, (140, 330, 40, 130))
    pygame.draw.circle(screen, LEAVES, (160, 300), 70)

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/32/02-landscape.py
```

The trunk is drawn before the leaves, so the circle of leaves covers the
top of the trunk.

::: try-this
Open `exercises/32/01-scene.py`. Draw a simple house:

- A large rectangle for the house body.
- A triangle (polygon) for the roof, sitting on top of the body.
- A small rectangle for the door, at the bottom of the body.
- A yellow circle for the sun in one corner.

Change the numbers until the scene looks right. Drawing skill does not
matter; getting the coordinates and the drawing order right is the
exercise. One possible answer is on the solutions page.
:::

## Homework

::: homework
### Problem 1: Flag

Open `exercises/32/homework/01-flag.py`. Draw a flag with three
horizontal stripes that fill the window. Each stripe has a different
color. Use `pygame.draw.rect` for each stripe.

### Problem 2: Target

Open `exercises/32/homework/02-target.py`. Draw a target: three circles
with the same center, one inside the other, in alternating colors (for
example red, white, red). The outer circle is the largest; the inner one
the smallest.

### Problem 3: Grid

Open `exercises/32/homework/03-grid.py`. Draw a 4x4 grid of cells that
covers the window. Use nested `for` loops to work out each cell's
position. Draw only the outlines of the cells (use a positive thickness)
so the grid lines show.

### Challenge: Chessboard

Open `exercises/32/homework/04-chessboard.py`. Draw an 8x8 chessboard.
A square where `(row + col) % 2 == 0` is light; the others are dark. Use
nested `for` loops. The board fills the 600x600 window.
:::

Stuck or finished? Open the
[homework solutions page](32-drawing-on-screen-solutions.html).
