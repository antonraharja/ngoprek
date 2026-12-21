# Homework 36, problem 1: a row of coins.
#
# Load exercises/36/coin.png once, before the loop. In the draw step, use a
# for loop to blit it 10 times in a row near the top of the window, with
# 10 pixels between the coins. Use coin_image.get_width() for the step, so
# the row still fits if the picture changes size.
#
# Run with: python exercises/36/homework/01-coin-row.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Coin row")
clock = pygame.time.Clock()

# Your code goes here: load the coin picture

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    # Your code goes here: blit the coin 10 times in a row
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
