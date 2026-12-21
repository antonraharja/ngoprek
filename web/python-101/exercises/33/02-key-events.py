# Chapter 33 example: print each key press and key release by name.
# Run with: python exercises/33/02-key-events.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            print(f"pressed: {pygame.key.name(event.key)}")
            if event.key == pygame.K_SPACE:
                print("jump")
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.KEYUP:
            print(f"released: {pygame.key.name(event.key)}")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
