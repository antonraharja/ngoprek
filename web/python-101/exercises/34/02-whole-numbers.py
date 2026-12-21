# Chapter 34a example: a Rect stores whole numbers, so small steps get lost.
# Run with: python exercises/34/02-whole-numbers.py

import pygame

rect = pygame.Rect(100, 100, 40, 40)
rect.x += 0.5
print(rect.x)
rect.x += 0.5
print(rect.x)
rect.x += 2.7
print(rect.x)

# A plain variable keeps the decimals
x = 100
x += 0.5
x += 0.5
x += 2.7
print(x)
print(round(x))
