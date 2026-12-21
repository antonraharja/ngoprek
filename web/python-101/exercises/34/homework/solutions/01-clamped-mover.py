# Homework 34 solution, problem 1: clamped mover.
# Run with: python exercises/34/homework/solutions/01-clamped-mover.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Clamped Mover")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 60, 60)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        rect.x -= speed
    if keys[pygame.K_RIGHT]:
        rect.x += speed
    if keys[pygame.K_UP]:
        rect.y -= speed
    if keys[pygame.K_DOWN]:
        rect.y += speed

    # Step 1: the four checks
    # if rect.left < 0:
    #     rect.left = 0
    # if rect.right > 800:
    #     rect.right = 800
    # if rect.top < 0:
    #     rect.top = 0
    # if rect.bottom > 600:
    #     rect.bottom = 600

    # Step 2: one line does the same
    rect.clamp_ip(screen.get_rect())

    screen.fill((20, 20, 40))
    pygame.draw.rect(screen, (100, 200, 255), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
