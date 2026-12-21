# Chapter 35 try-this: click score.
#
# Each left mouse click adds 1 to the score. Show "Score: N" at (10, 10).
# When the score reaches 5, also show "Done!" in the center of the window.
#
# Run with: python exercises/35/01-click-score.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click Score")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

score = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: on a left-button MOUSEBUTTONDOWN, add 1 to score

    screen.fill((20, 20, 40))
    # Your code goes here: render the score and blit it at (10, 10)

    # Your code goes here: when score reaches 5, blit "Done!" in the center
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
