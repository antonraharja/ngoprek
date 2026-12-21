# Homework 34a, problem 1: a bouncing ball with delta time.
#
# The ball moves 240 pixels per second along x and 160 pixels per second
# along y. Keep its position in x and y (they can have decimals) and copy it
# into ball.x and ball.y with round() every frame. Bounce off all four
# edges as in Chapter 34: put the ball back on the edge and set the
# direction.
#
# Run with: python exercises/34/homework/05-dt-ball.py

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

    # Your code goes here: move x and y, bounce, then copy them into ball

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
    pygame.display.flip()

pygame.quit()
