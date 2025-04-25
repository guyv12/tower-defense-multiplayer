import socket


class Connection:
    
    def __init__(self):
        self.HOST = '127.0.0.1'
        self.PORT = 2000

        self.tcp_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.tcp_socket.connect((self.HOST, self.PORT))
        print('[TCP] Connected to server')

        tcp_response = self.tcp_socket.recv(1024).decode()
        if tcp_response.strip() != "OK\0":
            raise ConnectionError(f"[TCP] Unexpected response: {tcp_response}")
        print('[TCP] Received OK from server')

        self.udp_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.udp_socket.bind(('', 0))

        self.udp_socket.sendto(b"OK", (self.HOST, self.PORT))
        print('[UDP] Sent initial OK to server')

        data, addr = self.udp_socket.recvfrom(1024)
        udp_response = data.decode()
        if udp_response.strip() != "OK\0":
            raise ConnectionError(f"[UDP] Unexpected response: {udp_response}")
        print('[UDP] Received OK from server')