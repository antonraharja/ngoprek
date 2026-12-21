# Homework 34, challenge: collect a target.
#
# A player square moves with the arrow keys and stays in the window. A
# target is drawn somewhere in the window. When the player's rect overlaps
# the target's rect, print "collected!" and move the target to a new random
# position. The new position must not overlap the player, or the target
# would be collected again at once.
#
# Run with: python exercises/34/homework/04-collect-target.py

import random

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Collect Target")
clock = pygame.time.Clock()

player = pygame.Rect(370, 270, 50, 50)
target = pygame.Rect(100, 100, 40, 40)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: move the player with get_pressed and keep it
    # inside the window

    # Your code goes here: on overlap, print "collected!" and move the target
    # to a random position that does not overlap the player

    screen.fill((20, 20, 30))
    pygame.draw.circle(screen, (255, 220, 0), target.center, target.width // 2)
    pygame.draw.rect(screen, (100, 200, 255), player)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
