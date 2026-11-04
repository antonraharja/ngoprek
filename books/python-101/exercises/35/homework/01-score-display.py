# Homework 35, problem 1: score display.
#
# Draw a number on screen that starts at 0. Press the Up arrow to increase
# it, the Down arrow to decrease it (minimum 0). The number must update
# immediately on screen.
#
# Run with: python exercises/35/homework/01-score-display.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Score Display")
clock = pygame.time.Clock()
font   = pygame.font.SysFont("arial", 48)

value = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # TODO: on KEYDOWN, change value with K_UP and K_DOWN

    screen.fill((20, 20, 40))
    # TODO: render value and blit it on screen
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
