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
        self.udp_socket.sendto(b"OK", (self.HOST, self.PORT))
        print('[UDP] Sent initial OK to server')

        # wait for udp's tcp connection-established-confirmation
        response = self.tcp_socket.recv(1024).decode()
        if response.strip() != "UDP_OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {response}")
        print('[UDP] Received OK from server')

    
    def send_movement(self, obj_id: int, x: int, y: int):
        payload = bytes([obj_id, x, y])
        self.tcp_socket.send(payload)

    
    def listen_udp(self):
        while self.running:
            try:
                data, addr = self.udp_socket.recvfrom(1024)
                decoded = data.decode()
                self.parse_game_data(decoded)
            except Exception as e:
                print(f"UDP receive error: {e}")
                

    def parse_game_data(self, data: str):
        """
        np. data = "0:10:20|1:30:40"
        """
        updates = data.split('|')
        for update in updates:
            obj_id, x, y = map(int, update.split(':'))
            self.positions[obj_id] = (x, y)
