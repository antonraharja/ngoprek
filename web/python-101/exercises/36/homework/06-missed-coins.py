# Homework 36a, challenge: missed coins.
#
# This is the falling coins example from Chapter 36a. Give the player 3
# lives. Each coin that falls out of the bottom of the window costs a life
# (and is removed from the group). Show "Lives: N" next to the score. At 0
# lives, stop the game: no new coins, nothing moves, and "Game Over" shows
# in the center. First remove the kill() lines from FallingCoin.update:
# a coin that removes itself with kill() in its own update cannot tell
# the game loop that it was missed. Check for missed coins in the game
# loop instead.
#
# Run with: python exercises/36/homework/06-missed-coins.py

import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(midbottom=(WIDTH // 2, HEIGHT - 10))
        self.x = self.rect.x    # exact position, can have decimals
        self.speed = 400        # pixels per second

    def update(self, dt, keys):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        # Stay inside the window
        if self.x < 0:
            self.x = 0
        if self.x > WIDTH - self.rect.width:
            self.x = WIDTH - self.rect.width
        self.rect.x = round(self.x)


class FallingCoin(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect()
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.bottom = 0            # start just above the window
        self.y = self.rect.y
        self.speed = random.randint(100, 250)

    def update(self, dt):
        self.y += self.speed * dt
        self.rect.y = round(self.y)
        if self.rect.top > HEIGHT:
            self.kill()                 # fell out of the window: remove it


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # A new coin every 0.6 seconds
    spawn_timer -= dt
    if spawn_timer <= 0:
        coins.add(FallingCoin(coin_image))
        spawn_timer = 0.6

    keys = pygame.key.get_pressed()
    player.update(dt, keys)
    coins.update(dt)

    # Coins that touch the player: removed from the group, one point each
    caught = pygame.sprite.spritecollide(player, coins, True)
    for coin in caught:
        score += 1
        coin_sound.play()

    # Your code goes here: check for missed coins; stop everything when game_over

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    # Your code goes here: show the lives in this text
    text = font.render(f"Score: {score}   Coins falling: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    # Your code goes here: Game Over in the center
    pygame.display.flip()

pygame.quit()
