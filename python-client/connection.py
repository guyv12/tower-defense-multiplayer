import socket


class Connection:
    
    def __init__(self):
        self.HOST = '127.0.0.1'
        self.PORT = 2000

        # create tcp socket and connect
        self.tcp_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.tcp_socket.connect((self.HOST, self.PORT))
        print('[TCP] Connected to server')

        # wait for tcp connection-established-confirmation
        response = self.tcp_socket.recv(1024).decode()
        if response.strip() != "TCP_OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {response}")
        print('[TCP] Received OK from server')


        # create udp socket and bind
        self.udp_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.udp_socket.bind(('', 0))

        # send initializer udp packet to the server
        self.udp_socket.sendto(b"OKP", (self.HOST, self.PORT))
        print('[UDP] Sent initial OK to server')

        # wait for udp's tcp connection-established-confirmation
        response = self.tcp_socket.recv(1024).decode()
        if response.strip() != "UDP_OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {response}")
        print('[UDP] Received OK from server')


    def send_spawn(self, obj_id: int, x: int, y: int, hp: int):
        payload = bytes(['S',obj_id, x, y, hp])
        self.tcp_socket.send(payload)
    

    def send_movement(self, obj_id: int, x: int, y: int):
        payload = bytes(['M', obj_id, x, y])
        self.udp_socket.sendto(payload, (self.HOST, self.PORT))

    
    def send_damage(self, attacker_id, attacked_id, value):
        payload = bytes(['D', attacker_id, attacked_id, value])
        self.tcp_socket.send(payload)
