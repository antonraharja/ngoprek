# Homework 35 solution, challenge: three lives.
# Run with: python exercises/35/homework/solutions/04-three-lives.py

import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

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
        pygame.draw.rect(surface, self.color, self.rect)


class Enemy:
    def __init__(self, player_rect):
        self.speed = 100        # pixels per second
        self.rect = pygame.Rect(0, 0, 40, 40)
        self.respawn(player_rect)

    def respawn(self, player_rect):
        # A rect 150 pixels bigger than the player on every side
        safe_zone = player_rect.inflate(300, 300)
        # Pick places until one is outside the safe zone; y starts at 80,
        # under the two text lines
        while True:
            self.x = random.randint(0, WIDTH - self.rect.width)
            self.y = random.randint(80, HEIGHT - self.rect.height)
            self.rect.x = self.x
            self.rect.y = self.y
            if not self.rect.colliderect(safe_zone):
                break

    def update(self, dt, player_rect):
        step = self.speed * dt
        # Step only when the gap is larger than one step, so the enemy
        # does not jump back and forth over the player's center
        gap_x = player_rect.centerx - self.rect.centerx
        gap_y = player_rect.centery - self.rect.centery
        if gap_x > step:
            self.x += step
        elif gap_x < -step:
            self.x -= step
        if gap_y > step:
            self.y += step
        elif gap_y < -step:
            self.y -= step
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)

    def draw(self, surface):
        pygame.draw.rect(surface, (220, 50, 50), self.rect)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Three Lives")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player = Player(380, 280)
enemies = []
for _ in range(3):
    enemies.append(Enemy(player.rect))
lives = 3
survived = 0.0          # seconds
game_over = False

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    if not game_over:
        survived += dt
        keys = pygame.key.get_pressed()
        player.update(dt, keys, screen.get_rect())
        for enemy in enemies:
            enemy.update(dt, player.rect)
            if enemy.rect.colliderect(player.rect):
                lives -= 1
                enemy.respawn(player.rect)
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    for enemy in enemies:
        enemy.draw(screen)
    player.draw(screen)

    score_text = font.render(f"Score: {int(survived)}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    lives_text = font.render(f"Lives: {lives}", True, (255, 200, 200))
    screen.blit(lives_text, (10, 44))

    if game_over:
        over_text = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over_text, over_text.get_rect(center=(WIDTH // 2, HEIGHT // 2)))

    pygame.display.flip()

pygame.quit()
