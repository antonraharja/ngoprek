# Chapter 34 example: arrow keys move a square that stays in the window and
# turns red while it touches a gray block.
# Run with: python exercises/34/03-touch-block.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Touch the block")
clock = pygame.time.Clock()

player = pygame.Rect(100, 270, 60, 60)
block = pygame.Rect(500, 200, 120, 200)
speed = 4

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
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

    if player.colliderect(block):
        color = (255, 60, 60)
    else:
        color = (80, 160, 255)

    # 3. Draw
    screen.fill((30, 30, 30))
    pygame.draw.rect(screen, (120, 120, 120), block)
    pygame.draw.rect(screen, color, player)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
