import socket
import time
import argparse
import sys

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

VALID ARGUMENTS
    IP          : valid IPv4 format (xxx.xxx.xxx.xxx)
    PORT        : 1-65535
    MAX_LEN     : 16-10000
    STEP_LEN    : 1-1000
    START_FROM  : 1-1000 (must be < MAX_LEN)
          
AUTHOR
    Sorathiya Viral - https://github.com/Sorathiya-Viral

VERSION
    2.0 (2026-02-15)
    """)
    sys.exit(0)


def validate_args(ip, port, max_len, step_len, start_from):
    """
    Standalone argument validator - returns True/False only.
    Note: This is a basic validation and can be enhanced with more robust checks
    """
    # IP validation (basic IPv4 format check)
    ip_parts = ip.strip().split('.')
    if len(ip_parts) != 4:
        return False
    for part in ip_parts:
        if not part.isdigit():
            return False
        num = int(part)
        if num < 0 or num > 255:
            return False
    
    # Port validation
    if not isinstance(port, int) or not (1 <= port <= 65535):
        return False
    
    # Length validations
    if not isinstance(max_len, int) or max_len < 16 or max_len > 10000:
        return False
    
    if not isinstance(step_len, int) or step_len < 1 or step_len > 1000:
        return False
    
    if not isinstance(start_from, int) or start_from < 1 or start_from > 1000:
        return False
    
    # Logical validation
    if start_from >= max_len:
        return False
    
    if step_len <= 0:
        return False
    
    return True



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

    if not validate_args(TARGET_IP, TARGET_PORT, max_len, step_len, start_from):
        print("\n[!] Invalid arguments provided. Please check the help manual for correct usage.\n")
        sys.exit(1)

    print("[*] FUZZING: Increasing buffer size until server crashes...\n")

    while start_from <= max_len:
        print(f"[*] Sending {start_from} bytes...")
        alive = send_payload(start_from, TARGET_IP, TARGET_PORT)
        if not alive:
            print(f"[+] Possible crash detected around length: {start_from}")
            break
        start_from += step_len
        time.sleep(1)
    else:
        print("\n[-] No crash detected up to max_len.")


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