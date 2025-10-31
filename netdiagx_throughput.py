# file: netdiagx_throughput.py
import socket, time, statistics, csv

SERVER_ADDR = ("127.0.0.1", 9000)
NUM_PACKETS = 1000
PAYLOAD = b"PING"
TIMEOUT = 1.0

latencies = []

with socket.create_connection(SERVER_ADDR, timeout=TIMEOUT) as s:
    for i in range(NUM_PACKETS):
        start = time.perf_counter()
        s.sendall(PAYLOAD)
        s.recv(4096)
        end = time.perf_counter()

        latency_ms = (end - start) * 1000
        latencies.append(latency_ms)

        # optional pacing
        # time.sleep(0.001)
