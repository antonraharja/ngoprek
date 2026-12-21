# Homework 35, problem 1: score display.
#
# Show a number on screen that starts at 0. Each press of the Up arrow adds
# 1, each press of the Down arrow takes 1 away, but it never goes below 0.
# The number on screen changes at once.
#
# Run with: python exercises/35/homework/01-score-display.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Score Display")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 72)

value = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: on KEYDOWN, change value with K_UP and K_DOWN

    screen.fill((20, 20, 40))
    # Your code goes here: render value and blit it on screen
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
