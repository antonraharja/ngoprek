# Homework 33, problem 2: click counter.
#
# Count how many times the user left-clicks in the window. Print the count
# to the terminal each time it increases.
#
# Run with: python exercises/33/homework/02-click-counter.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click Counter")
clock = pygame.time.Clock()

clicks = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # TODO: on a left-button MOUSEBUTTONDOWN, add 1 to clicks and print it

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
