# Part 7 mini-project: Collect-All-Coins. Collect the five coins before the
# 30-second timer reaches zero. Either result shows for 3 seconds, then the
# window closes.
#
# Run with: python projects/collect-all-coins/collect_all_coins.py

import pygame
import random

WIDTH, HEIGHT = 800, 600
FPS = 60
TIME_LIMIT = 30
COIN_COUNT = 5
COIN_R = 15
PLAYER_SIZE = 40
SPEED = 5

DARK_GREY = (64, 64, 64)
BLUE = (0, 0, 255)
YELLOW = (255, 255, 0)
WHITE = (255, 255, 255)
GREEN = (0, 255, 0)
RED = (255, 0, 0)

pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Collect-All-Coins")
clock = pygame.time.Clock()
font = pygame.font.SysFont("arial", 28)
large_font = pygame.font.SysFont("arial", 140)

player_rect = pygame.Rect(380, 280, PLAYER_SIZE, PLAYER_SIZE)

padding = COIN_R
coins = []
for _ in range(COIN_COUNT):
    x = random.randint(padding, WIDTH - padding)
    y = random.randint(padding, HEIGHT - padding)
    coins.append(pygame.Rect(x - COIN_R, y - COIN_R, COIN_R * 2, COIN_R * 2))

collected = 0
frames = 0
window_closed = False

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            window_closed = True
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

    remaining = [c for c in coins if not player_rect.colliderect(c)]
    collected += len(coins) - len(remaining)
    coins = remaining

    if len(coins) == 0:
        break

    frames += 1
    time_left = TIME_LIMIT - frames // FPS
    if time_left <= 0:
        break

    # 3. Draw
    screen.fill(DARK_GREY)
    for coin_rect in coins:
        pygame.draw.circle(screen, YELLOW, coin_rect.center, COIN_R)
    pygame.draw.rect(screen, BLUE, player_rect)

    count_surf = font.render(f"Coins: {collected} / {COIN_COUNT}", True, WHITE)
    screen.blit(count_surf, (10, 10))
    time_surf = font.render(f"Time: {time_left}", True, WHITE)
    screen.blit(time_surf, (WIDTH - time_surf.get_width() - 10, 10))

    # 4. Flip
    pygame.display.flip()
    clock.tick(FPS)

# Result screen. Closing the window during play skips it.
if not window_closed:
    if len(coins) == 0:
        message = large_font.render("You win!", True, GREEN)
    else:
        message = large_font.render("Time's up!", True, RED)
    screen.fill(DARK_GREY)
    screen.blit(message, ((WIDTH - message.get_width()) // 2,
                          (HEIGHT - message.get_height()) // 2))
    pygame.display.flip()
    pygame.time.wait(3000)

pygame.quit()
