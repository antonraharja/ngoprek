# Accepts TCP connections on a port and never answers.
# Usage: python3 blackhole.py PORT
# Stands in for a webhook that hangs. Stop it with Ctrl+C.
import socket
import sys

port = int(sys.argv[1])
s = socket.socket()
s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
s.bind(("127.0.0.1", port))
s.listen(100)
conns = []
while True:
    c, _ = s.accept()
    conns.append(c)  # keep it open, send nothing
