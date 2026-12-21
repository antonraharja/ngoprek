# Homework 34, problem 1: clamped mover.
#
# A square moves with the arrow keys. It must never leave the window.
# First write the four if checks, run it, then replace them with clamp_ip
# and check that it behaves the same.
#
# Run with: python exercises/34/homework/01-clamped-mover.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Clamped Mover")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 60, 60)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: move rect with get_pressed,
    # then keep it inside the window

    screen.fill((20, 20, 40))
    pygame.draw.rect(screen, (100, 200, 255), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
