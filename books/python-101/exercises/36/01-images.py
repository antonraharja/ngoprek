# Chapter 36 example: load two pictures from files and draw them.
# The arrow keys move the player picture.
# Run with: python exercises/36/01-images.py

import pygame


class Player:
    def __init__(self, image, x, y):
        self.image = image
        self.rect = image.get_rect(center=(x, y))
        self.x = self.rect.x    # exact position, can have decimals
        self.y = self.rect.y
        self.speed = 300        # pixels per second

    def update(self, dt, keys, area):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        if keys[pygame.K_UP]:
            self.y -= self.speed * dt
        if keys[pygame.K_DOWN]:
            self.y += self.speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        surface.blit(self.image, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Images")
clock = pygame.time.Clock()

# Load after set_mode: convert_alpha needs the window to exist
player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()

player = Player(player_image, 400, 300)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    screen.blit(coin_image, (100, 100))
    screen.blit(coin_image, (200, 100))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
