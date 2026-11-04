# Homework 35 solution, problem 1: score display.
# Run with: python exercises/35/homework/solutions/01-score-display.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Score Display")
clock  = pygame.time.Clock()
font   = pygame.font.SysFont("arial", 48)

value = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_UP:
                value += 1
            if event.key == pygame.K_DOWN:
                value = max(0, value - 1)

    screen.fill((20, 20, 40))
    surf = font.render(str(value), True, (255, 255, 255))
    screen.blit(surf, (10, 10))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
