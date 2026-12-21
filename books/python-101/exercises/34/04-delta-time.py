# Chapter 34a example: print the time each frame takes, in seconds.
# Run with: python exercises/34/04-delta-time.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time")
clock = pygame.time.Clock()

frame = 0
running = True
while running:
    dt = clock.tick(60) / 1000   # seconds since the last frame
    frame += 1
    if frame <= 5:
        print(dt)

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    pygame.display.flip()

pygame.quit()
