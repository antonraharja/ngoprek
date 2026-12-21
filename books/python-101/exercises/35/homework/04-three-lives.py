# Homework 35, challenge: three lives.
#
# The player (the Player class from Chapter 34a, below) must stay away from
# three red squares. Write a class Enemy: a 40x40 red square that moves
# toward the player at 100 pixels per second along each axis, and steps
# on an axis only when the gap there is larger than one step. When an
# enemy touches the player, the player loses a life and that enemy
# respawns at a random place at least 150 pixels away from the player and
# below the text lines (y from 80). The score is the number of whole
# seconds survived. Show "Score: N" and "Lives: N". At 0 lives, show
# "Game Over" in the center and stop the game.
#
# Run with: python exercises/35/homework/04-three-lives.py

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


# Your code goes here: the Enemy class


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Three Lives")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player = Player(380, 280)
enemies = []
# Your code goes here: add three enemies to the list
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
        # Your code goes here: move each enemy; on a touch, lose a life
        # and respawn that enemy away from the player
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    # Your code goes here: draw every enemy
    player.draw(screen)

    score_text = font.render(f"Score: {int(survived)}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    lives_text = font.render(f"Lives: {lives}", True, (255, 200, 200))
    screen.blit(lives_text, (10, 44))

    # Your code goes here: when game_over, show "Game Over" in the center

    pygame.display.flip()

pygame.quit()
