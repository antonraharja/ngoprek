# 31. From Python to pygame

So far every program you have written runs in the terminal, prints some
output, and exits. From here on, programs open a window and keep running
until the player closes it. The tool for this is **pygame**, a Python
library for making 2D games.

## What pygame is

A **library** is code someone else wrote so you can use it in your own
programs. `math` and `random` are libraries too, but they come with
Python (the standard library). pygame does not. It is a **package**: a
library published on the Python Package Index (PyPI), a public website of
Python packages. You install a package once, and then any program on
your computer can `import` it.

pygame gives your programs the ability to:

- Open a window.
- Draw shapes, images, and text.
- Read keyboard and mouse input.
- Play sounds.
- Control how fast the program runs.

You use the same Python you already know (`if`, `for`, functions,
classes), and pygame supplies the window and the tools to fill it.

## Installing pygame

Open VS Code, open your working folder (`C:\Workspace\Python\` on
Windows, `~/Workspace/Python/` on Ubuntu) with **File → Open Folder...**,
then open a terminal with **Terminal → New Terminal**. The terminal
starts in the working folder. Type the command for your system.

Windows:

```bash
python -m pip install pygame-ce
```

Ubuntu:

```bash
sudo apt install python3-pygame
```

On Windows, **pip** is Python's package installer. It downloads a
package from PyPI and installs it for the Python that runs it.
`python -m pip` means "run pip with this `python`", so the package goes
to the same Python that runs your programs. On Ubuntu, the system's
package manager `apt` installs pygame instead; it asks for your password.

Two versions of pygame exist, and both are used with `import pygame`:

- **pygame-ce** (community edition) is what you install on Windows. It
  supports Python 3.14.
- **pygame** is the original project. Ubuntu's `python3-pygame` is
  pygame 2.6.1. On Windows, `python -m pip install pygame` fails on
  Python 3.14 with a long error, because pygame 2.6.1 has no ready-made
  package for Python 3.14 and pip tries to build it from source.

Every program in this book runs on both.

::: warn
On Windows, do not install both. If you ran `python -m pip install
pygame` earlier, remove it first, then install pygame-ce:

```bash
python -m pip uninstall pygame
```

```bash
python -m pip install pygame-ce
```
:::

## Checking the install

Create a file named `check_pygame.py` in your working folder:

```python
import pygame

print(pygame.version.ver)
```

Run it:

```bash
python check_pygame.py
```

On Windows it prints something like this.

Output:

```text
pygame-ce 2.5.8 (SDL 2.32.10, Python 3.14.11)
2.5.8
```

The first line is a banner pygame prints whenever it is imported. The
second line is your `print`. Your version numbers may be different.

On Ubuntu it prints something like this.

Output:

```text
<frozen importlib._bootstrap>:491: RuntimeWarning: Your system is avx2 capable but pygame was not built with support for it. The performance of some of your blits could be adversely affected. Consider enabling compile time detection with environment variables like PYGAME_DETECT_AVX2=1 if you are compiling without cross compilation.
pygame 2.6.1 (SDL 2.32.10, Python 3.14.4)
Hello from the pygame community. https://www.pygame.org/contribute.html
2.6.1
```

The RuntimeWarning about avx2 is harmless. On a computer whose processor
supports avx2, it appears every time a pygame program starts on Ubuntu. The banner there is two lines, and the
last line is your `print`.

If you see a version number, pygame works.

### If you get ModuleNotFoundError

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/check_pygame.py", line 1, in <module>
    import pygame
ModuleNotFoundError: No module named 'pygame'
```

The Python that ran the file cannot find pygame. Check these in order:

1. The install command finished without an error. Run it again and read
   the last lines.
2. On Windows, you used `python -m pip`, not plain `pip`. Plain `pip`
   can belong to a different Python.
3. You ran the file with `python check_pygame.py` in the terminal. The
   **Run** button in VS Code uses the interpreter VS Code picked, which
   can be a different Python. Press **Ctrl + Shift + P**, type
   `Python: Select Interpreter`, and choose the Python you installed
   pygame for.
4. No file in your working folder is named `pygame.py`. Chapter 25
   showed that a file with a module's name hides the real module.

## Frames

A film or a flipbook looks like movement, but it is a series of still
pictures shown quickly one after another. Each picture is a **frame**.
A game works the same way: it draws a picture of the game, shows it,
changes things a little, draws the next picture, and so on, about 60
times every second. The number of frames per second is the **frame
rate**, written fps.

The part of the program that makes one frame and then repeats is the
**game loop**.

## The minimal pygame program

Here is the smallest pygame program that opens a window, keeps it open,
and closes when you click the X button. It is
`exercises/31/01-minimal-window.py`.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("My Game")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((0, 0, 0))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Run it:

```bash
python exercises/31/01-minimal-window.py
```

A black window, 800 pixels wide and 600 pixels tall, appears. Close it
with the X button. The terminal shows the pygame banner (on Ubuntu,
also the avx2 warning) and nothing else.

## What each line does

**`pygame.init()`** starts pygame's parts (display, keyboard, sound).
Call it once, before anything else.

**`screen = pygame.display.set_mode((800, 600))`** opens a window 800
pixels wide and 600 pixels tall. A pixel is one dot on the screen. The
return value is a **Surface** object: a picture you can draw on. The
argument is one tuple `(width, height)`, so there are two pairs of
parentheses: the outer pair is the function call, the inner pair is the
tuple.

**`pygame.display.set_caption("My Game")`** sets the text in the
window's title bar.

**`clock = pygame.time.Clock()`** creates a clock object that keeps the
frame rate steady.

**`running = True` and `while running:`** is the game loop. Each pass
through it makes one frame. Setting `running = False` ends the loop
after the current frame.

**`for event in pygame.event.get():`** goes through every **event**
(key press, mouse click, window button) that happened since the last
frame. Chapter 33 covers events.

**`if event.type == pygame.QUIT:`** is true when the player clicks the X
button. The program sets `running = False` so the loop ends.

**`screen.fill((0, 0, 0))`** paints the whole picture black. The tuple
is a color: `(red, green, blue)`, each from 0 to 255. Filling first
erases the previous frame.

**`pygame.display.flip()`** shows the finished picture in the window.
Drawing does not appear on screen as you do it; pygame draws on a hidden
picture, and `flip()` puts that whole picture in the window at once.
Without it the player never sees what you drew. Call it once per frame,
after all drawing.

**`clock.tick(60)`** waits just long enough that the loop runs at most
60 times per second. Without it the loop runs as fast as the computer
can, which uses a full CPU core for nothing. On a slow computer the loop
can run slower than 60 fps, never faster.

**`pygame.quit()`** shuts pygame down after the loop ends and closes the
window.

::: try-this
Open `exercises/31/01-minimal-window.py`. Inside the game loop, after
`clock.tick(60)`, add a line at the same indentation:

```python
    print("frame")
```

Run it. The terminal fills with `frame`, about 60 lines per second, while
the window is open. Close the window, change `clock.tick(60)` to
`clock.tick(2)`, and run it again: now two lines appear per second.
Remove the `print` line when you are done.
:::

## The game loop pattern

Every pygame program in this book repeats the same four steps in each
frame:

```text
1. Events   read keyboard, mouse and window events
2. Update   move things, check collisions, change the score
3. Draw     fill the background, draw everything
4. Show     flip() the picture to the window, then tick() the clock
```

A terminal program runs from top to bottom once. A game runs these four
steps over and over, about 60 times per second, and changes the world a
little each time. Most of the game is in steps 2 and 3.

## Homework

::: homework
### Problem 1: Different window size

Open `exercises/31/homework/01-window-size.py`. Change the window to
1024x768. Change the caption to `"Big Window"`. Run it and check that
the window is larger.

### Problem 2: Background color

Open `exercises/31/homework/02-background-color.py`. Change
`screen.fill(...)` to a color that is not black. Run the program twice
with two different colors.

### Problem 3: Two fills

Open `exercises/31/homework/03-two-fills.py`. Inside the game loop,
call `screen.fill` twice before `pygame.display.flip()`: first with red
`(255, 0, 0)`, then with blue `(0, 0, 255)`. Run it and look at the
color of the window. Explain why in a comment.

### Challenge: Shrinking window

Open `exercises/31/homework/04-shrinking-window.py`. Start with a
500x500 window. Each time the player presses the spacebar, make the
window 50 pixels smaller in both directions, down to a minimum of
100x100. Keyboard events come in Chapter 33; for now, these two lines
inside the `for event` loop detect one press of the spacebar:

```python
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
```

Call `pygame.display.set_mode(...)` again with the new size to resize
the window.
:::

Stuck or finished? Open the
[homework solutions page](31-from-python-to-pygame-solutions.html).
