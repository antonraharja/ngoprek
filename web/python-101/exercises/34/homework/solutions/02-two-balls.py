# Homework 34 solution, problem 2: two balls.
# Run with: python exercises/34/homework/solutions/02-two-balls.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Two Balls")
clock = pygame.time.Clock()

WIDTH = 800
HEIGHT = 600
radius = 20

# Ball a: center (ax, ay), velocity (adx, ady)
ax = 200
ay = 150
adx = 4
ady = 3

# Ball b: center (bx, by), velocity (bdx, bdy)
bx = 600
by = 400
bdx = -3
bdy = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    ax += adx
    ay += ady
    if ax - radius < 0:
        ax = radius
        adx = abs(adx)
    if ax + radius > WIDTH:
        ax = WIDTH - radius
        adx = -abs(adx)
    if ay - radius < 0:
        ay = radius
        ady = abs(ady)
    if ay + radius > HEIGHT:
        ay = HEIGHT - radius
        ady = -abs(ady)

    bx += bdx
    by += bdy
    if bx - radius < 0:
        bx = radius
        bdx = abs(bdx)
    if bx + radius > WIDTH:
        bx = WIDTH - radius
        bdx = -abs(bdx)
    if by - radius < 0:
        by = radius
        bdy = abs(bdy)
    if by + radius > HEIGHT:
        by = HEIGHT - radius
        bdy = -abs(bdy)

    screen.fill((10, 10, 10))
    pygame.draw.circle(screen, (255, 80, 80), (ax, ay), radius)
    pygame.draw.circle(screen, (80, 180, 255), (bx, by), radius)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
