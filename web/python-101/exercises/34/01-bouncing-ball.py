# Chapter 34 try-this: a bouncing ball.
#
# Make a ball bounce around the window on its own. Keep a pygame.Rect of
# 40x40 for the ball and start with dx = 3 and dy = 2. In every frame, add
# dx and dy to the rect's position, then use the bounce pattern from the
# chapter. Draw the ball with
# pygame.draw.circle(screen, color, ball.center, 20), using a color of
# your choice for color, for example (255, 200, 0).
#
# Run with: python exercises/34/01-bouncing-ball.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Bouncing Ball")
clock = pygame.time.Clock()

# Your code goes here: create the ball Rect and set dx = 3, dy = 2

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: move the ball, then bounce it off the four edges

    screen.fill((30, 30, 30))
    # Your code goes here: draw the ball
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
