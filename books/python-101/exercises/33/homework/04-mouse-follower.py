# Homework 33, challenge: mouse follower.
#
# Draw a small circle at the mouse position in every frame, so it follows
# the mouse. While the left button is held down, draw it in a different
# color. Use MOUSEBUTTONDOWN and MOUSEBUTTONUP to keep track of whether the
# button is held.
#
# Run with: python exercises/33/homework/04-mouse-follower.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse Follower")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: track whether the left button is held

    screen.fill((30, 30, 30))
    # Your code goes here: draw the circle at pygame.mouse.get_pos() in the right color
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
