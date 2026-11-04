# Homework 33 solution, problem 1: key reporter.
# Run with: python exercises/33/homework/solutions/01-key-reporter.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key Reporter")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    held = []
    if keys[pygame.K_LEFT]:
        held.append("left")
    if keys[pygame.K_RIGHT]:
        held.append("right")
    if keys[pygame.K_UP]:
        held.append("up")
    if keys[pygame.K_DOWN]:
        held.append("down")
    if keys[pygame.K_SPACE]:
        held.append("space")
    if keys[pygame.K_ESCAPE]:
        running = False

    if held:
        print(", ".join(held))
    else:
        print("no key")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(10)   # slow tick so terminal output is readable

pygame.quit()
