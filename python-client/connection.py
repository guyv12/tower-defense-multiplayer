import socket


class Connection:
    
    def __init__(self):
        self.HOST = '127.0.0.1'
        self.PORT = 2000

        self.tcp_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.tcp_socket.connect((self.HOST, self.PORT))
        print('[TCP] Connected to server')

        response = self.tcp_socket.recv(1024).decode()
        if response.strip() != "TCP_OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {response}")
        print('[TCP] Received OK from server')

        self.udp_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.udp_socket.bind(('', 0))

        self.udp_socket.sendto(b"OK", (self.HOST, self.PORT))
        print('[UDP] Sent initial OK to server')

        response = self.tcp_socket.recv(1024).decode()
        if response.strip() != "UDP_OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {response}")
        print('[UDP] Received OK from server')

    
    def send_movement(self, obj_id: int, x: int, y: int):
        payload = bytes([obj_id, x, y])
        self.tcp_socket.send(payload)
