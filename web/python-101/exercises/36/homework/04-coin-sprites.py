# Homework 36a, problem 1: coin sprites.
#
# Write a class Coin that is a pygame.sprite.Sprite. __init__ takes the
# picture and the center x, y, calls super().__init__(), and sets
# self.image and self.rect. Put 10 coins at random places in a Group, draw
# the group in every frame, and show "Coins: N" with len() of the group.
#
# Run with: python exercises/36/homework/04-coin-sprites.py

import random

import pygame

WIDTH = 800
HEIGHT = 600


# Your code goes here: the Coin class


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Coin sprites")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
# Your code goes here: a Group with 10 coins at random places

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    # Your code goes here: draw the group and show "Coins: N"
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
