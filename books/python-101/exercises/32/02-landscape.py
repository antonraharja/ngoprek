# Chapter 32 example: a complete drawing with sky, ground, a tree and the sun.
# Run with: python exercises/32/02-landscape.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Landscape")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
TRUNK = (110, 70, 30)
LEAVES = (20, 100, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Clear
    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # Tree: trunk first, then the leaves on top
    pygame.draw.rect(screen, TRUNK, (140, 330, 40, 130))
    pygame.draw.circle(screen, LEAVES, (160, 300), 70)

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
