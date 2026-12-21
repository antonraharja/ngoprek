# Homework 34a, problem 2: a Ball class.
#
# Write a class Ball. __init__ takes x, y (the center), vx, vy (pixels per
# second) and color, and stores them with a radius of 20. The method
# update(dt) moves the ball and bounces it off the four edges of the
# 800x600 window. The method draw(surface) draws the circle. Make a list of
# three balls with different positions, speeds and colors, and update and
# draw every ball in the list in each frame.
#
# Run with: python exercises/34/homework/06-ball-class.py

import pygame

WIDTH = 800
HEIGHT = 600

# Your code goes here: the Ball class

pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Ball class")
clock = pygame.time.Clock()

# Your code goes here: a list of three balls

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: update every ball

    screen.fill((10, 10, 10))
    # Your code goes here: draw every ball
    pygame.display.flip()

pygame.quit()
