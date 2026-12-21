# Homework 35 solution, problem 2: countdown.
# Run with: python exercises/35/homework/solutions/02-countdown.py

import math

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Countdown")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 120)
small_font = pygame.font.Font(None, 48)

time_left = 10.0

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if time_left > 0:
        time_left -= dt
        if time_left < 0:
            time_left = 0

    screen.fill((20, 20, 40))

    seconds = math.ceil(time_left)
    number = font.render(str(seconds), True, (255, 255, 255))
    screen.blit(number, number.get_rect(center=(400, 260)))

    if time_left == 0:
        message = small_font.render("Time's up!", True, (255, 100, 100))
        screen.blit(message, message.get_rect(center=(400, 360)))

    pygame.display.flip()

pygame.quit()
