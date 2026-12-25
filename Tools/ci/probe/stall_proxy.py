"""An HTTP proxy that lets one download from github.com stand still: stall_proxy.py PORT BYTES. The first connection that brings
that many bytes gets no more of them, without being closed. Every other connection works."""
import socket
import sys
import threading
import time

port, limit = int(sys.argv[1]), int(sys.argv[2])
stalled = threading.Event()


def pump(source, target, host, counts):
    total = 0
    try:
        while data := source.recv(65536):
            target.sendall(data)
            total += len(data)
            if counts and host == 'github.com' and total > limit and not stalled.is_set():
                stalled.set()
                print(f'STALL after {total} bytes from {host}', flush=True)
                time.sleep(3600)
        target.shutdown(socket.SHUT_WR)
    except OSError:
        pass


def handle(client):
    request = b''
    while b'\r\n\r\n' not in request:
        request += client.recv(65536)
    host, _, number = request.split()[1].decode().partition(':')
    server = socket.create_connection((host, int(number or 443)))
    client.sendall(b'HTTP/1.1 200 Connection established\r\n\r\n')
    print(f'connection to {host}', flush=True)
    threading.Thread(target=pump, args=(client, server, host, False), daemon=True).start()
    pump(server, client, host, True)


listener = socket.create_server(('127.0.0.1', port))
while True:
    threading.Thread(target=handle, args=(listener.accept()[0],), daemon=True).start()
