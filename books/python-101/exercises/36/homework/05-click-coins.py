# Homework 36a, problem 2: click the coins.
#
# Start from your answer to problem 1 (copied below). A left click on a
# coin removes it from the group with kill() and plays
# exercises/36/coin.wav. When no coin is left, show "All gone!" in the
# center.
#
# Run with: python exercises/36/homework/05-click-coins.py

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
        # Your code goes here: on a left click, remove the coin under the mouse

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    # Your code goes here: "All gone!" when the group is empty
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
