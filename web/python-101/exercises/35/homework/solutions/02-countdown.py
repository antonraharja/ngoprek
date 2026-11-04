# Homework 35 solution, problem 2: countdown timer.
# Run with: python exercises/35/homework/solutions/02-countdown.py

import math

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Countdown")
clock  = pygame.time.Clock()
font   = pygame.font.SysFont("arial", 64)
small  = pygame.font.SysFont("arial", 36)

elapsed = 0.0
DURATION = 10.0
done = False

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if not done:
        elapsed += 1 / 60
        if elapsed >= DURATION:
            elapsed = DURATION
            done = True

    remaining = math.ceil(DURATION - elapsed)

    screen.fill((20, 20, 40))

    if done:
        surf = small.render("Time's up!", True, (255, 100, 100))
        screen.blit(surf, ((800 - surf.get_width()) // 2, 260))
    else:
        surf = font.render(str(remaining), True, (255, 255, 255))
        screen.blit(surf, ((800 - surf.get_width()) // 2, 230))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
