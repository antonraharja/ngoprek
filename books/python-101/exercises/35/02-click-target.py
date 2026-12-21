# Chapter 35 example: click the target to score. Ten hits win.
# Run with: python exercises/35/02-click-target.py

import random

import pygame

WIDTH = 800
HEIGHT = 600
WIN_SCORE = 10


class Target:
    def __init__(self):
        self.radius = 30
        self.rect = pygame.Rect(0, 0, self.radius * 2, self.radius * 2)
        self.move()

    def move(self):
        # A random place that keeps the whole target inside the window,
        # below the score line
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.y = random.randint(50, HEIGHT - self.rect.height)

    def is_hit(self, pos):
        return self.rect.collidepoint(pos)

    def draw(self, surface):
        pygame.draw.circle(surface, (230, 60, 60), self.rect.center, self.radius)
        pygame.draw.circle(surface, (255, 255, 255), self.rect.center, self.radius // 2)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the target")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

# Text that never changes: render it once, before the loop
win_text = big_font.render("You win!", True, (255, 220, 0))
win_rect = win_text.get_rect(center=(WIDTH // 2, HEIGHT // 2))

target = Target()
score = 0
game_over = False

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.MOUSEBUTTONDOWN and not game_over:
            if event.button == 1 and target.is_hit(event.pos):
                score += 1
                target.move()

    # 2. Update
    if score >= WIN_SCORE:
        game_over = True

    # 3. Draw
    screen.fill((20, 20, 40))
    if not game_over:
        target.draw(screen)
    score_text = font.render(f"Score: {score}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    if game_over:
        screen.blit(win_text, win_rect)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
