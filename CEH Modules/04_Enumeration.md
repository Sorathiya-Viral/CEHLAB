# Enumeration

1. Enumeration concepts

    - What is enumeration ?
    - Information enumerated by attacker ?
    - Techniques for enumeration
        
        + Extract usernames using email IDs
        + Extract information using default password
        + Brute-force active directory
        + Extract information using DNS zone transfer
        + Extract user group from windows
        + Extract usernames using SNMP
        + Extract network resources & topology using SNMP
    
    - Services and ports to enumerate

        + TCP/UDP 53    - DNS Zone transfer
        + TCP/UDP 135   - Microsoft RPC endpoint mapper
        + UDP 137       - NetBIOS name service
        + TCP 139       - NetBIOS session service
        + TCP/UDP 445   - SMB over TCP (Direct host)
        + UDP 161       - Simple network management protocol (SNMP)
        + TCP/UDP 389   - Lightweight directory access protocol (LDAP)
        + TCP 2049      - Network file system (NFS)
        + TCP 25        - Simple mail transfer protocol (SMTP)
        + TCP/UDP 162   - SNMP trap
        + UDP 500       - Internet security association & key management protocol (ISAKMP) / Internet key exchange (IKE)
        + TCP 22        - Secure shell (SSH) / Secure file transfer protocol (SFTP)
        + TCP/UDP 3268  - Global catalog service
        + TCP/UDP 5060  - Not-encrypted session initiation protocol (SIP)
        + TCP/UDP 5061  - Encrypted session initiation protocol (SIP)
        + TCP/UDP 20    - File transfer protocol (FTP) - Data
        + TCP/UDP 21    - File transfer protocol (FTP) - Control
        + TCP 23        - Telnet
        + UDP 69        - Trivial file transfer protocol (TFTP)
        + TCP 179       - Border gateway protocol (BGP)

2. NetBIOS enumeration

    - NetBIOS name list
        
        | Name                              | NetBIOS code  | Type      | Information obtained (useful for blue team)                                                               |
        |-----------------------------------|---------------|-----------|-----------------------------------------------------------------------------------------------------------|
        | Workstation (computer)            | 00            | Unique    | Hostname; active SMB/CIFS endpoint; correlate to IPs and sessions.                                        |
        | Workstation (workgroup/domain)    | 00            | Group     | Workgroup or domain name advertised on the LAN.                                                           |
        | Messenger Service                 | 03            | Unique    | Legacy messaging service; can indicate presence of messenger/alerting services on computer or for user.   |
        | Remote Access Service (RAS)       | 06            | Unique    | RAS/VPN endpoints or dial-up services (legacy); remote access presence.                                   |
        | File Server (Server Service)      | 20            | Unique    | Presence of SMB file/printer sharing; target for SMB vulns and access checks.                             |
        | Remote Access / Print             | 21            | Unique    | Alternate RAS/print service registrations; additional remote services.                                    |
        | Microsoft Exchange / Mail         | 24            | Unique    | Legacy mail/Exchange-related registrations (historic indicators).                                         |
        | Messenger (alt)                   | 30            | Unique    | Additional messenger/notification registrations.                                                          |
        | Domain Controllers (group)        | 1C            | Group     | Lists machines providing DC services for the domain.                                                      |
        | Domain Controller (unique)        | 1F            | Unique    | Specific DC host name; priority target for AD-related checks.                                             |
        | Master Browser                    | 1D            | Unique    | Local subnet browse master — can indicate a machine collecting browse lists.                              |
        | Domain Master Browser             | 1B            | Unique    | Machine maintaining the domain-wide browse list.                                                          |
        | Browser Election                  | 1E            | Group     | Browser service election messages — helps map browse roles and topology.                                  |
    
    - Tools

        + Nbtstat utility
        + NetBIOS enumerator
        + Nmap
        + Global network inventory
        + Advanced IP scanner
        + Hyena
        + Nsauditor network security auditor
    
    - Enumerating user accounts (PsTools)

        | Tool          | Purpose                                                               | Common security use cases                                                 | Notes / precautions                                                           |
        |---------------|----------------------------------------------------------------------:|--------------------------------------------------------------------------:|-------------------------------------------------------------------------------|
        | PsExec        | Run processes on remote systems interactively or non‑interactively    | Remotely execute triage commands, drop responders, run escalation checks  | Requires admin creds/SMB; flagged by EDR; use signed binaries when possible   |
        | PsFile        | Show files opened on a system (local or remote)                       | Identify open/locked files by remote handles during incident response     | Reads open file list via admin RPC; limited to SMB-shared/open files          |
        | PsGetSid      | Display SID for machine or user                                       | Verify machine/user SID for account mapping and forensic correlation      | Read‑only; useful in AD investigations                                        |
        | PsInfo        | Query system info (uptime, OS, hotfixes)                              | Rapid asset inventory and baseline differences across hosts               | Can query multiple hosts; low impact                                          |
        | PsKill        | Kill processes by name or PID (local/remote)                          | Stop malicious processes during containment                               | May leave evidence in logs; EDR may block                                     |
        | PsList        | Detailed process listing (threads, memory)                            | Deep process inspection for suspicious parent/child relationships         | More detail than tasklist; requires admin                                     |
        | PsLoggedOn    | Show who is logged on locally and via resources                       | Determine user sessions, lateral movement, active attacker accounts       | Shows cached/interactive/remote logons                                        |
        | PsLogList     | Dump/parse event logs remotely                                        | Collect targeted event log segments for triage                            | Can export ranges; prefer filtered exports to reduce noise                    |
        | PsPasswd      | Change account passwords remotely                                     | Reset service or local account passwords during containment               | Requires credentials; changing passwords can disrupt services                 |
        | PsPing        | Network latency, bandwidth, and TCP ping                              | Network troubleshooting for suspected C2 or lateral movement              | More flexible than ICMP; useful for port checks                               |
        | PsService     | Query/control Windows services remotely                               | Identify and stop persistence via malicious services                      | Stopping services may affect stability; requires admin                        |
        | PsShutdown    | Shutdown/reboot remote machines                                       | Isolate compromised hosts quickly (planned containment)                   | Forces reboot; may disrupt investigations — prefer imaging first              |
        | PsSuspend     | Suspend/resume processes remotely                                     | Freeze malicious process for live analysis without terminating            | Suspended processes may hide activity; resume when done                       |
        | PsUptime      | Show system uptime (often via PsInfo)                                 | Identify recent reboots that may indicate attacker activity or AV actions | Useful indicator in timelines                                                 |
        | PsTools (pkg) | Bundle of above utilities                                             | Standard toolkit for remote triage and admin tasks                        | Keep suite updated; verify Microsoft signatures; watch for EDR alerts         |
    
    - Enumerating shared resources using Net View
    - NetBIOS enumeration using Ai

3. SNMP & LDAP enumeration

    - Working of SNMP
        
        1. Initialization
        2. Discovery
        
        3. Information exchange
            
            - Get request
            - GetNext request
            - Set request
            - GetBulk request
            - Response
            - Inform request
            - Trap
        
        4. Monitoring & management
    
    - Management information base (MIB)

        + DHCP.MIB
        + HOSTMIB.MIB
        + LNMIB2.MIB
        + MIB_II.MIB
        + WINS.MIB
    
    - Enumerating SNMP using SnmpWalk
    - Enumerating SNMP using Nmap
    
    - SNMP enumeration tools

        + snmp-check (snmp_enum module)
        + SoftPerfect Network Scanner
        + Network performance monitor
        + OpUtils
        + PRTG Network monitor
        + Engineer's Toolset
    
    - SNMP enumeration using Ai

    - Manual LDAP enumeration - Python script using ldap3 library
    - Automated LDAP enumeration - Nmap using ldap-brute NSE script
    
    - LDAP enumeration tools
        
        + Softerra LDAP administrator
        + ldapsearch
        + AD Explorer
        + LDAP Admin Tool
        + LDAP Account Manager
        + LDAP Search

4. NTP & NFS enumeration

    - NTP enumeration commands
        
        + ntpdate
        + ntptrace
        + ntpdc
        + ntpq
    
    - NTP enumeration tools

        + PRTG network monitor
        + Nmap
        + Wireshark
        + udp-proto-scanner
        + NTP server scanner
    
    - NFS enumeration commands

        + rpcinfo
        + showmount
    
    - NFS enumeration tools

        + RPCScan
        + SuperEnum

5. SMTP & DNS enumeration

    - SMTP enumeration using built in commands
        
        + SMTP VRFY
        + SMTP EXPN
        + SMTP RCPT
    
    - SMTP enumeration using Nmap
    - SMTP enumeration using Metasploit
    
    - SMTP enumeration tools
        
        + NetScanTools Pro
        + smtp-user-enum
    
    - SMTP enumeration using Ai

    - DNS enumeration using zone transfer
        
        + dig
        + nslookup
        + DNSRecon
    
    - DNS cache snooping
        
        + Non-recursive method
        + Recursive method
    
    - DNSSEC zone walking & tools

        + LDNS
        + DNSRecon
    
    - DNS enumeration using OWASP amass
    - DNS & DNSSEC enumeration using Ai
    
    - DNS enumeration tools
        
        + Knock
        + Raccoon
        + Subfinder
        + Turbolist3r
    
    - DNS enumeration using Ai

6. IPsec, VoIP, RPC, Unix/Linux & SMB enumeration

    - IPsec enumeration
        
        + Nmap
        + ike-scan
    
    - VoIP enumeration
        
        + Svmap
        + Metasploit
    
    - RPC enumeration
    
    - Unix/Linux user enumeration cmd utils
        
        + rusers
        + rwho
        + finger
    
    - SMB enumeration tools
        
        + Nmap
        + SMBMap
        + enum4linux
        + nullinux
    
    - Advance enumeration automation scripts using Ai

7. Enumeration countermeasures - SNMP, LDAP, NFS, SMTP, SMB, DNS
