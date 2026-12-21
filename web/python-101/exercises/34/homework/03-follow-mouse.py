# Homework 34, problem 3: follow the mouse.
#
# A square moves toward the mouse position. It does not jump to the mouse;
# it moves at most speed pixels per frame along x and at most speed along y,
# and it stops when it gets there. Hint: work out the difference between
# the mouse position and the square's center, first for x, then for y.
#
# Run with: python exercises/34/homework/03-follow-mouse.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Follow Mouse")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 50, 50)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Your code goes here: read pygame.mouse.get_pos() and move rect toward it

    screen.fill((20, 20, 20))
    pygame.draw.rect(screen, (255, 200, 50), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
