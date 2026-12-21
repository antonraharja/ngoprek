# Chapter 36 example: play a sound on each press of the spacebar.
# Run with: python exercises/36/02-sound.py

import pygame

pygame.init()
screen = pygame.display.set_mode((400, 300))
pygame.display.set_caption("Sound")
clock = pygame.time.Clock()

coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                coin_sound.play()

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
