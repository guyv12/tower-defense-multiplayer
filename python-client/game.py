import pygame    

from connection import *


def game():
    pygame.init()
    connection = Connection()
    GRID_WIDTH = 100
    GRID_HEIGHT = 100

    

    screen_width = 800
    screen_height = 600
    screen = pygame.display.set_mode((screen_width, screen_height))
    pygame.display.set_caption("WSAD rectangle")

    rect_grid_x = 50  # Start na gridzie
    rect_grid_y = 50
    obj_id = 1  # np. klient ma id = 1

    rect_width = screen_width // GRID_WIDTH
    rect_height = screen_height // GRID_HEIGHT
    rect_color = (255, 0, 0)

    clock = pygame.time.Clock()

    running = True
    while running:
        moved = False

        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

        keys = pygame.key.get_pressed()
        if keys[pygame.K_w]:
            rect_grid_y = max(0, rect_grid_y - 1)
            moved = True
        if keys[pygame.K_s]:
            rect_grid_y = min(GRID_HEIGHT - 1, rect_grid_y + 1)
            moved = True
        if keys[pygame.K_a]:
            rect_grid_x = max(0, rect_grid_x - 1)
            moved = True
        if keys[pygame.K_d]:
            rect_grid_x = min(GRID_WIDTH - 1, rect_grid_x + 1)
            moved = True

        if moved:
            connection.send_movement(obj_id, rect_grid_x, rect_grid_y)

        screen.fill((0, 0, 0))
        screen_x = rect_grid_x * rect_width
        screen_y = rect_grid_y * rect_height
        pygame.draw.rect(screen, rect_color, (screen_x, screen_y, rect_width, rect_height))
        pygame.display.flip()

        clock.tick(60)