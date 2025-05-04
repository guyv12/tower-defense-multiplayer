import pygame
import threading

from connection import Connection
from wsad_square import WsadSquare


class MultiGame:

    def __init__(self):
        self.connection = Connection()
        #self.game = WsadSquare()

        # <<< START TCP AND UDP LISTEN THREAD >>>
        self.tcp_thread = threading.Thread(target=self.listen_tcp, daemon=True)
        self.tcp_thread.start()
        self.udp_thread = threading.Thread(target=self.listen_udp, daemon=True)
        self.udp_thread.start()

        self.running = True
    

    def run(self):
        while self.running:
            moved = False

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False

            keys = pygame.key.get_pressed()
            if keys[pygame.K_w]:
                self.game.move(0, -1)
                moved = True
            if keys[pygame.K_s]:
                self.game.move(0, 1)
                moved = True
            if keys[pygame.K_a]:
                self.game.move(-1, 0)
                moved = True
            if keys[pygame.K_d]:
                self.game.move(1, 0)
                moved = True

            if keys[pygame.K_RETURN]:
                self.game.spawn()

            if keys[pygame.K_SPACE]:
                self.game.damage()


            if moved:
                self.connection.send_movement(self.game.get_ovj)

            self.game.draw_objects()

    
    def listen_udp(self):
        return


    def listen_tcp(self):
        return
