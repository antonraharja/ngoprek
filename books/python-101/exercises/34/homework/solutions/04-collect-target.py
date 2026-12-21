# Homework 34 solution, challenge: collect a target.
# Run with: python exercises/34/homework/solutions/04-collect-target.py

import random

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Collect Target")
clock = pygame.time.Clock()

player = pygame.Rect(370, 270, 50, 50)
target = pygame.Rect(100, 100, 40, 40)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        player.x -= speed
    if keys[pygame.K_RIGHT]:
        player.x += speed
    if keys[pygame.K_UP]:
        player.y -= speed
    if keys[pygame.K_DOWN]:
        player.y += speed
    player.clamp_ip(screen.get_rect())

    if player.colliderect(target):
        print("collected!")
        # Pick positions until one does not overlap the player
        while True:
            target.x = random.randint(0, 800 - target.width)
            target.y = random.randint(0, 600 - target.height)
            if not target.colliderect(player):
                break

    screen.fill((20, 20, 30))
    pygame.draw.circle(screen, (255, 220, 0), target.center, target.width // 2)
    pygame.draw.rect(screen, (100, 200, 255), player)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
