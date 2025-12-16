# 1. Legit Plugin (FINDS REAL DEVICES)
g++ -shared -o netscan_plugin.dll netscan_plugin.cpp -static-libgcc -static-libstdc++ -lws2_32

# 2. Vulnerable Scanner
g++ -o netscanner_vuln.exe netscanner_vuln.cpp -static-libgcc -static-libstdc++

# 3. TEST LEGIT (Shows your REAL network devices!)
.\netscanner_vuln.exe
# Enter: 192.168.1
# Output: ● 192.168.1.1 ● 192.168.1.10 etc.

# 4. RED TEAM HIJACK (Replace plugin)
g++ -shared -o netscan_plugin.dll malicious_plugin.cpp -static-libgcc -static-libstdc++

# 5. Run Hijacked Scanner
.\netscanner_vuln.exe

# POPUP + Fake scan results!
