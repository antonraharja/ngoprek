# Homework 36 solution, problem 2: click sound and coins.
# Run with: python exercises/36/homework/solutions/02-click-sound.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click sound and coins")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
positions = []

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            coin_sound.play()
            positions.append(event.pos)

    screen.fill((30, 30, 30))
    for pos in positions:
        screen.blit(coin_image, coin_image.get_rect(center=pos))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
