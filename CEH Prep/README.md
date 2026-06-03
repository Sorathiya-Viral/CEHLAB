## 1. Strategic Gameplan Checklist 80/20

[ ] Phase 1: Lab Familiarization
[ ] Phase 2: Master the Core Tools
[ ] Phase 3: Open-Book Environment Setup
[ ] Phase 4: CTF Scenario Practice
[ ] Phase 5: Theory Exam Drills
[ ] Phase 6: Final Triage

---

## 2. Comprehensive Resource & OSINT Checklist

[ ] TryHackMe - "Jr Penetration Tester" Path (`[tryhackme.com/path/outline/jrpenetrationtester](https://tryhackme.com/path/outline/jrpenetrationtester)`)
Purpose:The single best practical alternative to iLabs. Replicates the exact environment and attack methodologies you need for the Practical exam.

[ ] TryHackMe - Targeted Rooms (`[tryhackme.com/rooms](https://tryhackme.com/rooms)`)
Purpose:Complete the specific rooms for `sqli`, `crackthehash`, `wirectf` (Wireshark), and `hydra` to isolate and master the highest-frequency Practical challenges.

[ ] Boson ExSim-Max for CEH (`[boson.com/practice-exam/ethical-hacking-practice-exam](https://boson.com/practice-exam/ethical-hacking-practice-exam)`)
Purpose:The absolute gold standard for Theory exam preparation. Closely mimics the EC-Council multiple-choice difficulty and syntax-heavy questions.

[ ] GitHub Repository: Guide-CEH-Practical-Master (`[github.com/CyberSecurityUP/Guide-CEH-Practical-Master](https://github.com/CyberSecurityUP/Guide-CEH-Practical-Master)`)
Purpose:A massive open-source OSINT repository detailing the exact exam format, methodology, and tools needed to pass the Practical.

[ ] GitHub Repository: CEH-Practical-Notes by Samson-DVS (`[github.com/Samson-DVS/CEH-Practical-Notes](https://github.com/Samson-DVS/CEH-Practical-Notes)`)
Purpose:Use this to copy-paste pre-built command syntaxes into your own open-book reference guide so you don't have to memorize every single tool flag.

[ ] VulnHub - Kioptrix / Metasploitable (`vulnhub.com`)

---

## 3. Core Tool Mastery Checklist

Network Scanning & Reconnaissance

[ ] Nmap        : Network discovery, port scanning, OS detection, and NSE scripts
[ ] Netdiscover : Passive/active ARP reconnaissance on local subnets

Web Application Exploitation

[ ] Gobuster / Dirb         : Brute-forcing hidden web directories and admin panels
[ ] SQLMap                  : Automating SQL injection to dump databases and read tables
[ ] WPScan                  : Enumerating WordPress plugins, themes, and users
[ ] Burp Suite (Community)  : Intercepting HTTP traffic and manipulating parameters

Authentication & Password Cracking

[ ] Hydra                       : Online service brute-forcing (SSH, FTP, RDP, SMB)
[ ] Hashcat / John the Ripper   : Offline password hash cracking

System Enumeration & Exploitation

[ ] Metasploit Framework (MSFconsole)   : Finding and executing exploits (CVEs)
[ ] Searchsploit                        : Searching the Exploit-DB archive from the command line
[ ] Enum4linux / SMBclient              : Extracting data from Windows/Samba environments

Cryptography & Steganography (Crucial for Practical)

[ ] Steghide / OpenStego    : Hiding and extracting files within images (Linux/Windows)
[ ] Snow                    : Whitespace steganography extraction
[ ] BCTextEncoder           : Decoding text-based encryption
[ ] Wireshark               : Analyzing `.pcap` files for cleartext credentials and network anomalies

---

## 4. Theory Topic Checklist (High-Yield Only)

[ ] Nmap Command Flags          : Memorize what `-sS`, `-sT`, `-sX`, `-O`, `-sV`, `-p-`, and `-T4` do. You will be tested heavily on this.
[ ] Web Payloads                : Be able to visually identify an SQLi payload (`' OR 1=1 --`), an XSS payload (`<script>`), and an LFI payload (`../../../etc/passwd`).
[ ] Wireshark Traffic Analysis  : Know how to identify a DoS attack, ARP poisoning, or a port scan just by looking at a log snippet.
[ ] Malware Identification      : Know the functional differences between Trojans, Worms, Rootkits, and Ransomware.
[ ] Cryptography Basics         : Understand Hashing (MD5, SHA) vs. Symmetric Encryption (AES) vs. Asymmetric Encryption (RSA), and Public Key Infrastructure (PKI).
[ ] AI & Machine Learning       : Understand how AI is used for prompt injection, deepfakes, writing malicious code, and defensive log analysis.
[ ] Security Controls           : DMZ architecture, Honeypots, and Firewall/IDS evasion concepts.
[ ] Phases of Hacking           : Memorize the exact EC-Council methodology order (Reconnaissance -> Scanning -> Gaining Access -> Maintaining Access -> Covering Tracks).

---

## 5. Practical Challenge Checklist (The 20 Scenarios)

[ ] Scenario 1 : Subnet Discovery              : Given an IP range, find the live machine hosting a specific service (e.g., a Windows Server).
[ ] Scenario 2 : Port & Service Profiling      : Run a scan to determine the exact version number of an Apache or SSH service running on a target.
[ ] Scenario 3 : SMB/LDAP Enumeration          : Connect to an open SMB share without credentials (null session) and read a hidden text file.
[ ] Scenario 4 : Web Directory Brute-Forcing   : Find a hidden `/admin` or `/secret` folder on a web server.
[ ] Scenario 5 : Steganography Extraction      : Download an image file from a target server and extract a hidden password from it.
[ ] Scenario 6 : Automated SQL Injection       : Use `sqlmap` against a vulnerable URL parameter to find the database name and extract the administrator's password hash.
[ ] Scenario 7 : Hash Cracking                 : Identify the hash type (e.g., MD5) of the extracted password and crack it using a wordlist (`rockyou.txt`).
[ ] Scenario 8 : Online Brute-Forcing          : Use Hydra and a provided wordlist to crack open an FTP or SSH login.
[ ] Scenario 9 : Exploit Delivery              : Use Metasploit to exploit a vulnerable, outdated service (e.g., EternalBlue or an old Tomcat server) to gain a reverse shell.

### Modules Tested on BOTH Theory & Practical

[ ] Module 03 : Scanning Networks
Focus:Nmap command syntax, host discovery, port scanning, and OS fingerprinting.

[ ] Module 04 : Enumeration
Focus:Extracting data/usernames via SMB, SNMP, and LDAP protocols.

[ ] Module 05 : Vulnerability Analysis
Focus:Identifying vulnerabilities, matching them to known CVEs, and understanding vulnerability scanner outputs.

[ ] Module 06 : System Hacking
Focus:Exploitation, privilege escalation, hash dumping, maintaining access, and covering tracks.

[ ] Module 13 : Hacking Web Servers
Focus:Server architecture vulnerabilities and finding hidden web directories.

[ ] Module 14 : Hacking Web Applications
Focus:Identifying and exploiting OWASP Top 10 vulnerabilities (specifically XSS and LFI/RFI).

[ ] Module 15 : SQL Injection
Focus:Automating database extraction (SQLMap) and identifying manual injection syntax (`' OR 1=1 --`).

[ ] Module 20 : Cryptography
Focus:Using steganography extraction tools, recognizing hashing algorithms, and understanding PKI.


### Modules Tested ONLY on CEH Theory

[ ] Module 02 : Footprinting and Reconnaissance
Focus:OSINT tools, Google dorks, DNS footprinting, and passive information gathering.

[ ] Module 07 : Malware Threats
Focus:Identifying characteristics of Trojans, ransomware, worms, and fileless malware.

[ ] Module 08 : Sniffing
Focus:Wireshark packet analysis, recognizing ARP poisoning, and MAC spoofing concepts.

[ ] Module 09 : Social Engineering
Focus:Phishing, tailgating, baiting, and understanding psychological triggers.

[ ] Module 11 : Session Hijacking
Focus:TCP/IP hijacking concepts and Man-in-the-Middle (MITM) attack methodologies.