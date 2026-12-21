# Homework 32, problem 1: flag.
#
# Draw a flag with three horizontal stripes that fill the window. Each
# stripe has a different color. Use pygame.draw.rect for each stripe.
#
# Run with: python exercises/32/homework/01-flag.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Flag")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((64, 64, 64))

    # Your code goes here: draw the three stripes
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
