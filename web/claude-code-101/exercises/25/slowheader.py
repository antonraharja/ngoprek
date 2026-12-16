# Sends half an HTTP request and waits for the server to close the connection.
# Usage: python3 slowheader.py PORT SECONDS
import socket
import sys
import time

port, limit = int(sys.argv[1]), float(sys.argv[2])
s = socket.create_connection(("localhost", port))
s.sendall(b"GET / HTTP/1.1\r\nHost: localhost\r\n")
s.settimeout(limit)
start = time.time()
try:
    data = s.recv(1024)
    print(f"closed by server after {time.time() - start:.1f}s: {data[:40]!r}")
except socket.timeout:
    print(f"still open after {limit:.0f}s")
