import socket
import time
import argparse
import sys

def send_payload(length, TARGET_IP, TARGET_PORT):
    """Send length 'A' bytes and return True only if server responds normally."""
    data = b"A" * length
    s = None
    try:
        s = socket.socket()
        s.settimeout(0.5)
        s.connect((TARGET_IP, TARGET_PORT))
        s.sendall(data)
        
        # CRITICAL: Require actual response data (not just connection)
        response = s.recv(1024)
        s.close()
        
        # Server crashed/dropped = empty response OR connection reset
        if len(response) == 0:
            print(f"\n[!] NO RESPONSE at length {length} (server crashed)")
            return False
            
        return True
        
    except (socket.timeout, ConnectionRefusedError, ConnectionResetError):
        print(f"\n[!] CONNECTION FAILED at length {length}")
        return False
    except Exception as e:
        print(f"\n[!] Exception at length {length}: {e}")
        return False
    finally:
        if s:
            try:
                s.close()
            except:
                pass


def main(TARGET_IP, TARGET_PORT, max_len, step_len, start_from):
    print("[*] FUZZING: Increasing buffer size until server crashes...\n")
    
    length = start_from or 10  # Default starting length if not provided
    step   = step_len or 10  # Default step length if not provided
    max_len = max_len or 512  # Default max length if not provided

    while length <= max_len:
        print(f"[*] Sending {length} bytes...")
        alive = send_payload(length, TARGET_IP, TARGET_PORT)
        if not alive:
            print(f"[+] Possible crash detected around length: {length}")
            break
        length += step
        time.sleep(1)
    else:
        print("\n[-] No crash detected up to max_len.")


def print_help():
    print("""
Fuzzer for Buffer Overflow Vulnerability Detection
---------------------------------------------------------------------

SYNOPSIS
    python3 fuzz.py [-i IP] [-p PORT] [-ml MAX_LEN] [-sl STEP_LEN] [-sf START_FROM]
    python3 fuzz.py [--ip IP] [--port PORT] [--max-len MAX_LEN] [--step-len STEP_LEN]
            [--start-from START_FROM] [-h] [--help]

DESCRIPTION
    Designed to identify buffer overflow vulnerabilities in TCP services
    by incrementally increasing payload size until a crash is detected. Ideal for testing vulnserver by Sorathiya Viral.

    Tested with vulnserver only, but can be adapted for other TCP services by modifying the payload and response handling logic.

OPTIONS
    -i IP       --ip IP             Target IP address (REQUIRED)
    -p PORT     --port PORT         Target TCP port (REQUIRED) [1-65535]
    -ml N       --max-len N         Maximum payload length (default: 512)
    -sl N       --step-len N        Payload increment step (default: 10)
    -sf N       --start-from N      Starting payload length (default: 10)

    -h          --help              Show this help message and exit

AUTHOR
    Sorathiya Viral - https://github.com/Sorathiya-Viral

VERSION
    1.0 (2026-02-07)
    """)
    sys.exit(0)


if __name__ == "__main__":

    for arg in sys.argv[1:]:
        if arg in ['-h', '--help']:
            print_help()

    # Check for no args or help flag first
    if len(sys.argv) == 1:
        print("\n[!] No arguments provided. Use -h or --help for usage information.\n")

    parser = argparse.ArgumentParser(
        add_help=False,
        description='Fuzzer for vulnserver to identify buffer overflow vulnerabilities by incrementally increasing payload size until crash.'
    )

    parser.add_argument('-i', '--ip', type=str, required=True, help='Target IP')
    parser.add_argument('-p', '--port', type=int, required=True, help='Target Port')
    parser.add_argument('-ml', '--max-len', type=int, default=512, help='Max payload length')
    parser.add_argument('-sl', '--step-len', type=int, default=10, help='Step increment')
    parser.add_argument('-sf', '--start-from', type=int, default=10, help='Start length')

    try:
        args = parser.parse_args()
        main(args.ip, args.port, args.max_len, args.step_len, args.start_from)
    except SystemExit:
        print("\n[!] Something is wrong with the arguments provided .... Use following Help Manual for correct usage.\n")
        print_help()