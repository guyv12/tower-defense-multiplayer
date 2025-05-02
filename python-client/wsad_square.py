import pygame


class GameObject:

    def __init__(self, id: int, hp: int, x: int, y: int):
        self.id = id
        self.hp = hp
        self.x = x
        self.y = y


class WsadSquare:

    def __init__(self):
        self.objects = []
        self.init_game()


    def __del__(self):
        pygame.quit()


    def init_game(self):
        pygame.init()
        self.GRID_WIDTH = 100
        self.GRID_HEIGHT = 100

        self.screen_width = 800
        self.screen_height = 600
        self.screen = pygame.display.set_mode((self.screen_width, self.screen_height))
        pygame.display.set_caption("WSAD rectangle")

        self.rect_width = self.screen_width // self.GRID_WIDTH
        self.rect_height = self.screen_height // self.GRID_HEIGHT
        self.rect_color = (255, 0, 0)

        self.clock = pygame.time.Clock()
        self.running = True

        self.obj_id = 1

        self.player_obj = None


    def spawn(self):
        if self.player_obj is None:
            self.player_obj = GameObject(self.obj_id, 100, 50, 50)
            self.objects.append(self.player_obj)


    def damage(self):
        if self.player_obj:
            self.player_obj.hp -= 50

            if self.player_obj.hp <= 0:
                self.objects.remove(self.player_obj)
                self.player_obj = None


    def move(self, dx, dy):
        if self.player_obj:
            self.player_obj.x = max(0, min(self.GRID_WIDTH - 1, self.player_obj.x + dx))
            self.player_obj.y = max(0, min(self.GRID_HEIGHT - 1, self.player_obj.y + dy))


    def draw_objects(self):
        self.screen.fill((0, 0, 0))
        
        for obj in self.objects:
            px = obj.x * self.rect_width
            py = obj.y * self.rect_height
            pygame.draw.rect(self.screen, self.rect_color, (px, py, self.rect_width, self.rect_height))

        pygame.display.flip()
        self.game.clock.tick(60)

