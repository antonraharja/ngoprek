# Part 7 mini-project: Coin Collector. Arrow keys move the player; touching
# the coin adds 1 to the score and spawns a new coin at a random position.
#
# Run with: python projects/06-coin-collector/coin_collector.py

import pygame
import random

WIDTH, HEIGHT = 800, 600
DARK_GREY = (64, 64, 64)
BLUE = (0, 0, 255)
YELLOW = (255, 255, 0)
WHITE = (255, 255, 255)
PLAYER_SIZE = 40
COIN_RADIUS = 15
SPEED = 5


def spawn_coin():
    padding = COIN_RADIUS
    x = random.randint(padding, WIDTH - padding)
    y = random.randint(padding, HEIGHT - padding)
    return (x, y)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Coin Collector")
clock = pygame.time.Clock()
font = pygame.font.SysFont("arial", 28)

player_rect = pygame.Rect(380, 280, PLAYER_SIZE, PLAYER_SIZE)
coin = spawn_coin()
score = 0

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        player_rect.x -= SPEED
    if keys[pygame.K_RIGHT]:
        player_rect.x += SPEED
    if keys[pygame.K_UP]:
        player_rect.y -= SPEED
    if keys[pygame.K_DOWN]:
        player_rect.y += SPEED
    player_rect.clamp_ip(screen.get_rect())

    coin_x, coin_y = coin
    coin_rect = pygame.Rect(coin_x - COIN_RADIUS, coin_y - COIN_RADIUS,
                            COIN_RADIUS * 2, COIN_RADIUS * 2)
    if player_rect.colliderect(coin_rect):
        score += 1
        coin = spawn_coin()

    # 3. Draw
    screen.fill(DARK_GREY)
    pygame.draw.circle(screen, YELLOW, coin, COIN_RADIUS)
    pygame.draw.rect(screen, BLUE, player_rect)
    score_surf = font.render(f"Score: {score}", True, WHITE)
    screen.blit(score_surf, (10, 10))

    # 4. Flip
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
