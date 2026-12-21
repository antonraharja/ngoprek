# Homework 36 solution, problem 1: a row of coins.
# Run with: python exercises/36/homework/solutions/01-coin-row.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Coin row")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
step = coin_image.get_width() + 10

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    for i in range(10):
        screen.blit(coin_image, (20 + i * step, 20))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
