# Homework 32, problem 2: target.
#
# Draw a target: three circles with the same center, one inside the other,
# in alternating colors (for example red, white, red). The outer circle is
# the largest; the inner one the smallest.
#
# Run with: python exercises/32/homework/02-target.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Target")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((200, 200, 200))

    # Your code goes here: draw the three circles
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
