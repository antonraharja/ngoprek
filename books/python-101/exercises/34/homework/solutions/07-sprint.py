# Homework 34a solution, challenge: sprint.
# Run with: python exercises/34/homework/solutions/07-sprint.py

import pygame


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # normal speed, pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LSHIFT]:
            speed = self.speed * 2
            self.color = (255, 160, 60)
        else:
            speed = self.speed
            self.color = (80, 160, 255)

        if keys[pygame.K_LEFT]:
            self.x -= speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += speed * dt
        if keys[pygame.K_UP]:
            self.y -= speed * dt
        if keys[pygame.K_DOWN]:
            self.y += speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        pygame.draw.rect(surface, self.color, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Sprint")
clock = pygame.time.Clock()

player = Player(380, 280)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
