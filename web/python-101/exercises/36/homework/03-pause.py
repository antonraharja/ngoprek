# Homework 36, challenge: pause.
#
# This is the game states example from the chapter. Add a fourth state,
# "paused". In the play state, P switches to paused; in the paused state,
# P switches back to play. While paused, the time does not go down, Space
# does not score, and the screen shows "Paused" and "Press P to go on".
#
# Run with: python exercises/36/homework/03-pause.py

import pygame

WIDTH = 800
HEIGHT = 600
ROUND_TIME = 5          # seconds


def draw_centered(surface, font, text, y):
    image = font.render(text, True, (255, 255, 255))
    surface.blit(image, image.get_rect(center=(WIDTH // 2, y)))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Game states")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 48)

state = "title"
score = 0
time_left = 0.0

running = True
while running:
    dt = clock.tick(60) / 1000

    # 1. Events: what a key does depends on the state
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN and event.key == pygame.K_SPACE:
            if state == "title":
                score = 0
                time_left = ROUND_TIME
                state = "play"
            elif state == "play":
                score += 1
            elif state == "game_over":
                state = "title"
        # Your code goes here: P switches between play and paused

    # 2. Update: only the play state changes anything
    if state == "play":
        time_left -= dt
        if time_left <= 0:
            state = "game_over"

    # 3. Draw: each state has its own screen
    screen.fill((20, 20, 40))
    if state == "title":
        draw_centered(screen, font, "Space Race", 250)
        draw_centered(screen, font, "Press Space to start", 330)
    elif state == "play":
        draw_centered(screen, font, f"Press Space! Score: {score}", 250)
        draw_centered(screen, font, f"Time: {time_left:.1f}", 330)
    elif state == "game_over":
        draw_centered(screen, font, f"Game over. Score: {score}", 250)
        draw_centered(screen, font, "Press Space for the title", 330)

    # Your code goes here: the paused screen

    # 4. Show
    pygame.display.flip()

pygame.quit()
