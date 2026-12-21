# Part 7 mini-project: Coin Collector. Arrow keys move the player; touching
# the coin adds 1 to the score and moves the coin. A round lasts 30 seconds.
# R starts a new round. The best score is kept while the program runs.
#
# Run with: python projects/06-coin-collector/coin_collector.py

import math
import random

import pygame

WIDTH = 800
HEIGHT = 600
ROUND_TIME = 30         # seconds

DARK_GRAY = (64, 64, 64)
BLUE = (40, 110, 230)
YELLOW = (255, 220, 0)
WHITE = (255, 255, 255)


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)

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
        pygame.draw.rect(surface, BLUE, self.rect)


class Coin:
    def __init__(self, player_rect):
        self.radius = 15
        self.rect = pygame.Rect(0, 0, self.radius * 2, self.radius * 2)
        self.move(player_rect)

    def move(self, player_rect):
        # Pick places until one does not touch the player; y starts at
        # 40, under the text line
        while True:
            self.rect.x = random.randint(0, WIDTH - self.rect.width)
            self.rect.y = random.randint(40, HEIGHT - self.rect.height)
            if not self.rect.colliderect(player_rect):
                break

    def draw(self, surface):
        pygame.draw.circle(surface, YELLOW, self.rect.center, self.radius)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Coin Collector")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 80)

player = Player(380, 280)
coin = Coin(player.rect)
score = 0
best = 0
time_left = ROUND_TIME
game_over = False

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
            if event.key == pygame.K_r and game_over:
                # New round: everything except best starts again
                player = Player(380, 280)
                coin.move(player.rect)
                score = 0
                time_left = ROUND_TIME
                game_over = False

    # 2. Update
    if not game_over:
        keys = pygame.key.get_pressed()
        player.update(dt, keys, screen.get_rect())

        if player.rect.colliderect(coin.rect):
            score += 1
            coin.move(player.rect)

        time_left -= dt
        if time_left <= 0:
            time_left = 0
            game_over = True
            if score > best:
                best = score

    # 3. Draw
    screen.fill(DARK_GRAY)
    if not game_over:
        coin.draw(screen)
    player.draw(screen)

    score_text = font.render(f"Score: {score}", True, WHITE)
    screen.blit(score_text, (10, 10))
    time_text = font.render(f"Time: {math.ceil(time_left)}", True, WHITE)
    screen.blit(time_text, time_text.get_rect(midtop=(WIDTH // 2, 10)))
    best_text = font.render(f"Best: {best}", True, WHITE)
    screen.blit(best_text, best_text.get_rect(topright=(WIDTH - 10, 10)))

    if game_over:
        over_text = big_font.render(f"Time's up! Score: {score}", True, YELLOW)
        screen.blit(over_text, over_text.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
        again_text = font.render("Press R to play again", True, WHITE)
        screen.blit(again_text, again_text.get_rect(center=(WIDTH // 2, HEIGHT // 2 + 60)))

    # 4. Show
    pygame.display.flip()

pygame.quit()
