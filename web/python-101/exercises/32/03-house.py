# Chapter 32 try-this answer: one possible house scene.
# Run with: python exercises/32/03-house.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Scene")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
WALL = (139, 90, 43)
ROOF = (200, 50, 50)
DOOR = (70, 40, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # House body: top-left corner (300, 280), 200 wide, 170 tall
    pygame.draw.rect(screen, WALL, (300, 280, 200, 170))

    # Roof: its two bottom corners sit on the top edge of the body (y = 280)
    pygame.draw.polygon(screen, ROOF, [(280, 280), (400, 160), (520, 280)])

    # Door: drawn after the body so it appears on top; bottom edge at y = 450
    pygame.draw.rect(screen, DOOR, (375, 370, 50, 80))

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
