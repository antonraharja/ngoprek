# Homework 34a solution, problem 1: a bouncing ball with delta time.
# Run with: python exercises/34/homework/solutions/05-dt-ball.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time ball")
clock = pygame.time.Clock()

x = 380.0
y = 280.0
vx = 240    # pixels per second, along x
vy = 160    # pixels per second, along y
ball = pygame.Rect(round(x), round(y), 40, 40)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    x += vx * dt
    y += vy * dt

    # x and y are the top-left corner; the ball is 40 pixels wide and tall
    if x < 0:
        x = 0
        vx = abs(vx)
    if x > 800 - 40:
        x = 800 - 40
        vx = -abs(vx)
    if y < 0:
        y = 0
        vy = abs(vy)
    if y > 600 - 40:
        y = 600 - 40
        vy = -abs(vy)

    ball.x = round(x)
    ball.y = round(y)

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
    pygame.display.flip()

pygame.quit()
