import pygame    


# NGL that's AI generated code - will defo be rebuilt, for now it stays for simple tests

def game():
    pygame.init()

    screen_width = 800
    screen_height = 600
    screen = pygame.display.set_mode((screen_width, screen_height))
    pygame.display.set_caption("WSAD rectangle")

    rect_x = 400
    rect_y = 300
    rect_width = 50
    rect_height = 50
    rect_color = (255, 0, 0)

    speed = 5

    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

        keys = pygame.key.get_pressed()
        if keys[pygame.K_w]:
            rect_y -= speed
        if keys[pygame.K_s]:
            rect_y += speed
        if keys[pygame.K_a]:
            rect_x -= speed
        if keys[pygame.K_d]:
            rect_x += speed

        screen.fill((0, 0, 0))
        pygame.draw.rect(screen, rect_color, (rect_x, rect_y, rect_width, rect_height))
        pygame.display.flip()

        pygame.time.Clock().tick(60)