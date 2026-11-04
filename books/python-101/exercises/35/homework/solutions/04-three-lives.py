# Homework 35 solution, challenge: three lives.
# Run with: python exercises/35/homework/solutions/04-three-lives.py

import pygame
import random

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Three Lives")
clock  = pygame.time.Clock()
font   = pygame.font.SysFont("arial", 28)
large  = pygame.font.SysFont("arial", 64)
W, H   = 800, 600

player    = pygame.Rect(370, 270, 50, 50)
coin      = pygame.Rect(random.randint(0, W-30), random.randint(0, H-30), 30, 30)
enemies   = [pygame.Rect(random.randint(0, W-40), random.randint(0, H-40), 40, 40)
             for _ in range(3)]
score     = 0
lives     = 3
speed     = 4
enemy_speed = 2
game_over = False

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    if not game_over:
        keys = pygame.key.get_pressed()
        if keys[pygame.K_LEFT]:
            player.x -= speed
        if keys[pygame.K_RIGHT]:
            player.x += speed
        if keys[pygame.K_UP]:
            player.y -= speed
        if keys[pygame.K_DOWN]:
            player.y += speed
        player.clamp_ip(pygame.Rect(0, 0, W, H))

        for enemy in enemies:
            if enemy.centerx < player.centerx:
                enemy.x += enemy_speed
            elif enemy.centerx > player.centerx:
                enemy.x -= enemy_speed
            if enemy.centery < player.centery:
                enemy.y += enemy_speed
            elif enemy.centery > player.centery:
                enemy.y -= enemy_speed

            if player.colliderect(enemy):
                lives -= 1
                enemy.x = random.randint(0, W - enemy.width)
                enemy.y = random.randint(0, H - enemy.height)
                if lives <= 0:
                    game_over = True
                    break

        if not game_over and player.colliderect(coin):
            score += 1
            coin.x = random.randint(0, W - coin.width)
            coin.y = random.randint(0, H - coin.height)

    screen.fill((20, 20, 40))
    pygame.draw.circle(screen, (255, 220, 0), coin.center, coin.width // 2)
    for enemy in enemies:
        pygame.draw.rect(screen, (220, 50, 50), enemy)
    pygame.draw.rect(screen, (100, 200, 255), player)

    screen.blit(font.render(f"Score: {score}", True, (255, 255, 255)), (10, 10))
    screen.blit(font.render(f"Lives: {lives}", True, (255, 200, 200)), (10, 44))

    if game_over:
        surf = large.render("Game Over", True, (255, 80, 80))
        screen.blit(surf, ((W - surf.get_width()) // 2, (H - surf.get_height()) // 2))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
