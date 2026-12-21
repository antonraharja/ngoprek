# Chapter 33 try-this: print the name and number of each key pressed.
#
# In the event loop, add a KEYDOWN handler that prints
# f"pressed: {pygame.key.name(event.key)} {event.key}". Run it and press a
# few letters and the arrow keys. Then hold one key down for two seconds:
# how many lines does it print?
#
# Run with: python exercises/33/01-print-key.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Print Key")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        # Your code goes here: add the KEYDOWN handler

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
