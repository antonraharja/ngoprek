# Homework 36a solution, problem 2: click the coins.
# Run with: python exercises/36/homework/solutions/05-click-coins.py

import random

import pygame

WIDTH = 800
HEIGHT = 600


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
coins = pygame.sprite.Group()
for _ in range(10):
    x = random.randint(20, WIDTH - 20)
    y = random.randint(60, HEIGHT - 20)
    coins.add(Coin(coin_image, x, y))

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            # sprites() gives a list copy, so kill() inside the loop is safe
            for coin in coins.sprites():
                if coin.rect.collidepoint(event.pos):
                    coin.kill()
                    coin_sound.play()

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if len(coins) == 0:
        done = font.render("All gone!", True, (255, 220, 0))
        screen.blit(done, done.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
