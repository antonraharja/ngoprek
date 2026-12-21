# Homework 32, problem 3: grid.
#
# Draw a 4x4 grid of cells that covers the window. Use nested for loops to
# work out each cell's position. Draw only the outlines of the cells (use a
# positive thickness) so the grid lines show.
#
# Run with: python exercises/32/homework/03-grid.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Grid")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))

    # Your code goes here: draw the grid with nested for loops
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
