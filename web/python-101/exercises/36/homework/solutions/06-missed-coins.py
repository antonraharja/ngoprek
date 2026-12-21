# Homework 36a solution, challenge: missed coins.
# Run with: python exercises/36/homework/solutions/06-missed-coins.py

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


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
lives = 3
game_over = False
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if not game_over:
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

        # Coins that fell out of the window: removed, one life each
        for coin in coins.sprites():
            if coin.rect.top > HEIGHT:
                coin.kill()
                lives -= 1
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    text = font.render(f"Score: {score}   Lives: {lives}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if game_over:
        over = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over, over.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()

pygame.quit()
