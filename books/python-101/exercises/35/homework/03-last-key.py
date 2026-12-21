# Homework 35, problem 3: last key.
#
# Show "Press a key" in the center of the window. After each key press,
# show "Last key: " and the key's name instead, for example
# "Last key: left", still centered. Use pygame.key.name (Chapter 33).
#
# Run with: python exercises/35/homework/03-last-key.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Last Key")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 64)

message = "Press a key"

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: on KEYDOWN, change message

    screen.fill((20, 20, 40))
    # Your code goes here: render message and blit it centered
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
