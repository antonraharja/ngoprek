# Homework 35 solution, problem 3: last key.
# Run with: python exercises/35/homework/solutions/03-last-key.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Last Key")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 64)

message = "Press a key"

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            message = f"Last key: {pygame.key.name(event.key)}"

    screen.fill((20, 20, 40))
    text = font.render(message, True, (255, 255, 255))
    text_rect = text.get_rect(center=screen.get_rect().center)
    screen.blit(text, text_rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
