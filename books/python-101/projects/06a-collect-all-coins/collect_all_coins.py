# Part 7 mini-project: Collect-All-Coins. Collect the five coins before the
# 30-second timer reaches zero. A title screen, the game, and a game over
# screen; Space moves between them, Escape ends the program.
#
# Run with: python projects/06a-collect-all-coins/collect_all_coins.py

import math
import random

import pygame

WIDTH = 800
HEIGHT = 600
TIME_LIMIT = 30         # seconds
COIN_COUNT = 5
FOLDER = "projects/06a-collect-all-coins/"

BACKGROUND = (40, 40, 50)
WHITE = (255, 255, 255)
GREEN = (80, 220, 80)
RED = (240, 70, 70)


class Player(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(WIDTH // 2, HEIGHT // 2))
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


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(topleft=(x, y))


# Fill coins with COIN_COUNT coins that touch neither the player nor
# each other.
def place_coins(coins, image, player):
    coins.empty()               # remove the coins of the last round
    # Keep coins at least 60 pixels away from the player
    no_coin_zone = player.rect.inflate(120, 120)
    while len(coins) < COIN_COUNT:
        x = random.randint(0, WIDTH - image.get_width())
        y = random.randint(40, HEIGHT - image.get_height())
        coin = Coin(image, x, y)
        if coin.rect.colliderect(no_coin_zone):
            continue
        if pygame.sprite.spritecollideany(coin, coins):
            continue
        coins.add(coin)


def draw_centered(surface, font, text, color, y):
    image = font.render(text, True, color)
    surface.blit(image, image.get_rect(center=(WIDTH // 2, y)))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Collect-All-Coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 110)

player_image = pygame.image.load(FOLDER + "player.png").convert_alpha()
coin_image = pygame.image.load(FOLDER + "coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound(FOLDER + "coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

state = "title"
time_left = 0.0
won = False
wait = 0.0              # seconds before Space works on the game over screen

running = True
while running:
    dt = clock.tick(60) / 1000

    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False
            if event.key == pygame.K_SPACE:
                if state == "title":
                    # Start a round
                    player = Player(player_image)
                    players = pygame.sprite.Group(player)
                    place_coins(coins, coin_image, player)
                    time_left = TIME_LIMIT
                    state = "play"
                elif state == "game_over" and wait <= 0:
                    state = "title"

    # 2. Update
    if state == "play":
        keys = pygame.key.get_pressed()
        player.update(dt, keys, screen.get_rect())

        caught = pygame.sprite.spritecollide(player, coins, True)
        for coin in caught:
            coin_sound.play()

        time_left -= dt
        if len(coins) == 0:
            won = True
            wait = 1.0
            state = "game_over"
        elif time_left <= 0:
            time_left = 0
            won = False
            wait = 1.0
            state = "game_over"
    elif state == "game_over":
        wait -= dt

    # 3. Draw
    screen.fill(BACKGROUND)
    if state == "title":
        draw_centered(screen, big_font, "Collect-All-Coins", WHITE, 220)
        draw_centered(screen, font, f"Collect {COIN_COUNT} coins in {TIME_LIMIT} seconds.", WHITE, 320)
        draw_centered(screen, font, "Arrow keys move. Press Space to start.", WHITE, 370)
    elif state == "play":
        coins.draw(screen)
        players.draw(screen)
        collected = COIN_COUNT - len(coins)
        count_text = font.render(f"Coins: {collected} / {COIN_COUNT}", True, WHITE)
        screen.blit(count_text, (10, 10))
        time_text = font.render(f"Time: {math.ceil(time_left)}", True, WHITE)
        screen.blit(time_text, time_text.get_rect(topright=(WIDTH - 10, 10)))
    elif state == "game_over":
        coins.draw(screen)
        players.draw(screen)
        if won:
            draw_centered(screen, big_font, "You win!", GREEN, 260)
        else:
            draw_centered(screen, big_font, "Time's up!", RED, 260)
        if wait <= 0:
            draw_centered(screen, font, "Press Space for the title, Escape to quit.", WHITE, 360)

    # 4. Show
    pygame.display.flip()

pygame.quit()
