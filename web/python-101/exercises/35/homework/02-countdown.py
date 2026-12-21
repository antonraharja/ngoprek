# Homework 35, problem 2: countdown.
#
# Show a countdown from 10 to 0 in the center of the window. Keep the time
# left in seconds in time_left and take dt away from it in every frame.
# Show whole seconds: math.ceil(x) rounds x up to a whole number, so
# math.ceil(9.2) is 10 and math.ceil(0.4) is 1. When time_left reaches 0,
# stop counting, show 0, and show "Time's up!" under it.
#
# Run with: python exercises/35/homework/02-countdown.py

import math

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Countdown")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 120)
small_font = pygame.font.Font(None, 48)

time_left = 10.0

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: take dt away from time_left, but not below 0

    screen.fill((20, 20, 40))
    # Your code goes here: draw the whole seconds, and "Time's up!" at 0
    pygame.display.flip()

pygame.quit()
