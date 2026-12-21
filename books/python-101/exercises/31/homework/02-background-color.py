# Homework 31, problem 2: background color.
#
# Change the screen.fill(...) tuple to a color that is not black.
# Run the program twice with two different colors.
#
# Run with: python exercises/31/homework/02-background-color.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Colored Background")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: change this color to one that is not black
    screen.fill((0, 0, 0))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
