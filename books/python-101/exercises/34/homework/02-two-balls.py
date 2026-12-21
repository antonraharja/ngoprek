# Homework 34, problem 2: two balls.
#
# Two balls start at different positions with different velocities. Both
# bounce off all four walls on their own. Each ball has a different color.
# The balls are circles stored as a center and a radius, not as Rects.
# Hint: the ball's left edge is x - radius, its right edge x + radius.
#
# Run with: python exercises/34/homework/02-two-balls.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Two Balls")
clock = pygame.time.Clock()

WIDTH = 800
HEIGHT = 600
radius = 20

# Ball a: center (ax, ay), velocity (adx, ady)
ax = 200
ay = 150
adx = 4
ady = 3

# Ball b: center (bx, by), velocity (bdx, bdy)
bx = 600
by = 400
bdx = -3
bdy = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: move ball a and bounce it off the four walls

    # Your code goes here: move ball b and bounce it off the four walls

    screen.fill((10, 10, 10))
    pygame.draw.circle(screen, (255, 80, 80), (ax, ay), radius)
    pygame.draw.circle(screen, (80, 180, 255), (bx, by), radius)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
