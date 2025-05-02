import pygame
import threading

from connection import Connection


class Game:

    def __init__(self):
        pygame.init()
        self.connection = Connection()

        self.GRID_WIDTH = 100
        self.GRID_HEIGHT = 100

        self.screen_width = 800
        self.screen_height = 600
        self.screen = pygame.display.set_mode((self.screen_width, self.screen_height))
        pygame.display.set_caption("WSAD rectangle")

        self.rect_grid_x = 50
        self.rect_grid_y = 50

        self.obj_id = 1  # later will be assigned properly

        self.rect_width = self.screen_width // self.GRID_WIDTH
        self.rect_height = self.screen_height // self.GRID_HEIGHT
        self.rect_color = (255, 0, 0)

        self.clock = pygame.time.Clock()
        self.running = True

        # <<< START UDP LISTEN THREAD >>>
        self.udp_thread = threading.Thread(target=self.listen_udp, daemon=True)
        self.udp_thread.start()


    def run(self):
        while self.running:
            moved = False

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False

            keys = pygame.key.get_pressed()
            if keys[pygame.K_w]:
                self.rect_grid_y = max(0, self.rect_grid_y - 1)
                moved = True
            if keys[pygame.K_s]:
                self.rect_grid_y = min(self.GRID_HEIGHT - 1, self.rect_grid_y + 1)
                moved = True
            if keys[pygame.K_a]:
                self.rect_grid_x = max(0, self.rect_grid_x - 1)
                moved = True
            if keys[pygame.K_d]:
                self.rect_grid_x = min(self.GRID_WIDTH - 1, self.rect_grid_x + 1)
                moved = True

            if moved:
                self.connection.send_movement(self.obj_id, self.rect_grid_x, self.rect_grid_y)

            self.screen.fill((0, 0, 0))
            screen_x = self.rect_grid_x * self.rect_width
            screen_y = self.rect_grid_y * self.rect_height
            pygame.draw.rect(self.screen, self.rect_color, (screen_x, screen_y, self.rect_width, self.rect_height))
            pygame.display.flip()

            self.clock.tick(60)

    
    def listen_udp(self):
        while self.running:
            try:
                data, addr = self.connection.udp_socket.recvfrom(1024)
                decoded = data.decode()
                self.parse_game_data(decoded)

            except Exception as e:
                print(f"UDP listening error: {e}")
                break


    def parse_game_data(self, data: str):
        if data:
            players = data.split('|')
            for player in players:
                obj_id, x, y = map(int, player.split(':'))
                if obj_id == self.obj_id:
                    print(f"x:{x}, y:{y}")
                    self.rect_grid_x = x
                    self.rect_grid_y = y

