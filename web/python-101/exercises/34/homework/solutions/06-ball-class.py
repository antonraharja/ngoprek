# Homework 34a solution, problem 2: a Ball class.
# Run with: python exercises/34/homework/solutions/06-ball-class.py

import pygame

WIDTH = 800
HEIGHT = 600


class Ball:
    def __init__(self, x, y, vx, vy, color):
        self.x = x          # center, can have decimals
        self.y = y
        self.vx = vx        # pixels per second
        self.vy = vy
        self.color = color
        self.radius = 20

    def update(self, dt):
        self.x += self.vx * dt
        self.y += self.vy * dt
        if self.x - self.radius < 0:
            self.x = self.radius
            self.vx = abs(self.vx)
        if self.x + self.radius > WIDTH:
            self.x = WIDTH - self.radius
            self.vx = -abs(self.vx)
        if self.y - self.radius < 0:
            self.y = self.radius
            self.vy = abs(self.vy)
        if self.y + self.radius > HEIGHT:
            self.y = HEIGHT - self.radius
            self.vy = -abs(self.vy)

    def draw(self, surface):
        center = (round(self.x), round(self.y))
        pygame.draw.circle(surface, self.color, center, self.radius)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Ball class")
clock = pygame.time.Clock()

balls = [
    Ball(200, 150, 240, 180, (255, 80, 80)),
    Ball(600, 400, -180, 300, (80, 180, 255)),
    Ball(400, 300, 120, -240, (120, 220, 120)),
]

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    for ball in balls:
        ball.update(dt)

    screen.fill((10, 10, 10))
    for ball in balls:
        ball.draw(screen)
    pygame.display.flip()

pygame.quit()
