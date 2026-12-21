# Chapter 33 example: print each mouse button press with its position.
# Run with: python exercises/33/03-mouse-events.py

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            print(f"button {event.button} at {event.pos}")

    # Draw a small circle where the mouse is now
    mx, my = pygame.mouse.get_pos()
    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 255, 0), (mx, my), 10)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
