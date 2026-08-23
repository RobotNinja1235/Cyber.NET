import socket
import sys
from clients_requests import handle_client_request

SERVER_ADDRESS = ('127.0.0.1', 11100)
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(SERVER_ADDRESS)
server.listen()

while True:
    client, addr = server.accept()
    print('Got connection from', addr)
    try:
        while True:
            message = client.recv(1024)
            if not message:
                break
            print(message)
            try:
                result = handle_client_request(message)
            except Exception as e:
                result = f"Error handling request: {e}".encode()
            client.send(result)
    except Exception as e:
        print(f"Error: {e}")
    finally:
        print(f"Client {addr} disconnected")
        client.close()
