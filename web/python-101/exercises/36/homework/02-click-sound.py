# Homework 36, problem 2: click sound and coins.
#
# Each left click plays exercises/36/coin.wav and leaves a coin picture
# centered where the mouse was. Keep the click positions in a list and
# draw a coin at every position in the list in each frame.
#
# Run with: python exercises/36/homework/02-click-sound.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click sound and coins")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
# Your code goes here: load the sound and make an empty list of positions

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: on a left click, play the sound and keep the
        # position

    screen.fill((30, 30, 30))
    # Your code goes here: draw a coin centered on every kept position
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
