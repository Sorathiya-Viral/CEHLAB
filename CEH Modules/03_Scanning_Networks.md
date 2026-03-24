# Network Scanning

1. Network scanning concepts

    - Overview of network scanning

        + Types of scanning - Port, Network, Vulnerability
        + Objectives of network scanning
    
    - TCP communication

        + TCP header

            - Source port
            - Destination port
            - Sequence no
            - Acknowledgement no
            - Offset
            - Res
            - TCP flags
            - Window
            - TCP checksum
            - Urgent pointer
            - Options
        
        + TCP flags

            - PSH - push
            - RST - reset
            - ACK - acknowledgement
            - URG - urgent
            - SYN - Synchronize
            - FIN - fish
        
        + TCP/IP communication

            - Session establishment / Threeway handshake
                
                1. SYN
                2. SYN + ACK, ACK
                3. ACK, ACK
            
            - Session termination
                
                1. FIN
                2. ACK, ACK
                3. FIN
                4. ACK, ACK
    
    - Tools

        + Nmap
        + Zenmap
        + Hping3
        + Metasploit
        + NetScanTools Pro
        + sx
        + RustScan
        + MegaPing
        + SolarWinds Engineer's Toolset
        + PRTG Network Monitor

2. Host discovery

    - Host discovery techniques

        + ICMP ping scan
            - ICMP echo ping
            - ICMP echo ping sweep
            - ICMP timestamp ping
            - ICMP addresss mask ping
        + ARP ping scan
        + UDP ping scan
        + TCP ping scan
            - TCP SYN ping
            - TCP ACK ping
        + IP protocol ping scan
    
    - Host discovery using Ai

    - Ping sweep tools

        + Angry IP scanner
        + Colasoft ping tools
        + Advanced IP scanner
        + OpUtils

3. Ports & services discovery

    - List of common ports & services
        
        | Name              | Port/Protocol         | Description                                   |
        |-------------------|-----------------------|-----------------------------------------------|
        | echo              | 7/tcp, udp            |                                               |
        | discard           | 9/tcp, udp            | sink null                                     |
        | systat            | 11/tcp                | Users                                         |
        | daytime           | 13/tcp, udp           |                                               |
        | netstat           | 15/tcp, udp           |                                               |
        | qotd              | 17/tcp, udp           | Quote                                         |
        | chargen           | 19/tcp, udp           | ttytst source                                 |
        | ftp-data          | 20/tcp                | ftp data transfer                             |
        | ftp               | 21/tcp                | ftp command                                   |
        | ssh               | 22/tcp                | Secure Shell                                  |
        | telnet            | 23/tcp                |                                               |
        | SMTP              | 25/tcp                | Email server                                  |
        | time              | 37/tcp, udp           | Timeserver                                    |
        | rlp               | 39/tcp, udp           | resource location                             |
        | domain            | 53/tcp, udp           | domain name server                            |
        | sql*net           | 66/tcp, udp           | Oracle SQL*net                                |
        | bootps            | 67/udp                | bootp server                                  |
        | bootpc            | 68/udp                | bootp client                                  |
        | tftp              | 69/udp                | Trivial File Transfer                         |
        | gopher            | 70/tcp                | gopher server                                 |
        | finger            | 79/tcp                | Finger                                        |
        | www-http          | 80/tcp, udp           | WWW                                           |
        | www-https         | 80/tcp                | WWW                                           |
        | kerberos          | 88/tcp, udp           | Kerberos                                      |
        | pop2              | 109/tcp               | PostOffice V.2                                |
        | Pop3              | 110/tcp               | PostOffice V.3                                |
        | sunrpc            | 111/tcp, udp          | RPC 4.0 portmapper                            |
        | auth/ident        | 113/tcp, udp          | Authentication Service                        |
        | audionews         | 114/tcp, udp          | Audio News Multicast                          |
        | nntp              | 119/tcp               | Usenet Network News Transfer                  |
        | ntp               | 123/udp               | Network Time Protocol                         |
        | netbios-ns        | 137/tcp, udp          | NETBIOS Name Service                          |
        | netbios-dgm       | 138/tcp, udp          | NETBIOS Datagram Service                      |
        | netbios-ssn       | 139/tcp, udp          | NETBIOS Session Service                       |
        | imap              | 143/tcp, udp          | Internet Message Access Protocol              |
        | sql-net           | 150/tcp, udp          | SQL-NET                                       |
        | sqlsrv            | 156/tcp, udp          | SQL Service                                   |
        | snmp              | 161/tcp, udp          | SNMP                                          |
        | snmp-trap         | 162/tcp, udp          |                                               |
        | cmip-man          | 163/tcp, udp          | CMIP/TCP Manager                              |
        | cmip-agent        | 164/tcp, udp          | CMIP/TCP Agent                                |
        | irc               | 194/tcp, udp          | Internet Relay Chat                           |
        | at-rtmp           | 201/tcp, udp          | AppleTalk Routing Maintenance                 |
        | at-nbp            | 202/tcp, udp          | AppleTalk Name Binding                        |
        | at-3              | 203/tcp, udp          | AppleTalk                                     |
        | at-echo           | 204/tcp, udp          | AppleTalk Echo                                |
        | at-5              | 205/tcp, udp          | AppleTalk                                     |
        | at-zis            | 206/tcp, udp          | AppleTalk Zone Information                    |
        | at-7              | 207/tcp, udp          | AppleTalk                                     |
        | at-8              | 208/tcp, udp          | AppleTalk                                     |
        | ipx               | 213/tcp, udp          | Novell                                        |
        | imap3             | 220/tcp, udp          | Interactive Mail Access Protocol v3           |
        | aurp              | 387/tcp, udp          | AppleTalk Update-Based Routing                |
        | netware-ip        | 396/tcp, udp          | Novell Netware over IP                        |
        | rmt               | 411/tcp, udp          | Remote mt                                     |
        | kerberos-ds       | 445/tcp, udp          | Microsoft DS                                  |
        | isakmp            | 500/udp               | ISAKMP/IKE                                    |
        | fcp               | 510/tcp               | First Class Server                            |
        | exec              | 512/tcp               | BSD rexecd(8)                                 |
        | comsat/biff       | 512/udp               | Used by mail system to notify users           |
        | login             | 513/tcp               | BSD rlogind(8)                                |
        | who               | 513/udp               | whod BSD rwhod(8)                             |
        | shell             | 514/tcp               | cmd BSD rshd(8)                               |
        | syslog            | 514/udp               | BSD syslogd(8)                                |
        | printer           | 515/tcp, udp          | spooler BSD lpd(8)                            |
        | talk              | 517/tcp, udp          | BSD talkd(8)                                  |
        | ntalk             | 518/udp               | SunOS talkd(8)                                |
        | netnews           | 532/tcp, udp          | Readnews                                      |
        | uucp              | 540/tcp, udp          | uucpd BSD uucpd(8)                            |
        | klogin            | 543/tcp, udp          | Kerberos Login                                |
        | kshell            | 544/tcp, udp          | Kerberos Shell                                |
        | ekshell           | 545/tcp               | krcmd Kerberos encrypted remote shell –kfall  |
        | pcserver          | 600/tcp               | ECD Integrated PC board srvr                  |
        | mount             | 635/udp               | NFS Mount Service                             |
        | pcnfs             | 640/udp               | PC-NFS DOS Authentication                     |
        | bwnfs             | 650/udp               | BW-NFS DOS Authentication                     |
        | flexlm            | 744/tcp, udp          | Flexible License Manager                      |
        | kerberos-adm      | 749/tcp, udp          | Kerberos Administration                       |
        | kerberos          | 750/tcp, udp          | kdc Kerberos authentication                   |
        | kerberos_master   | 751/tcp, udp          | Kerberos authentication                       |
        | krb_prop          | 754/tcp               | Kerberos slave propagation                    |
        | applix            | 999/udp               | Applixware                                    |
        | socks             | 1080/tcp, udp         | Socks Proxy                                   |
        | kpop              | 1109/tcp              | Pop with Kerberos                             |
        | ms-sql-s          | 1433/tcp, udp         | Microsoft SQL Server                          |
        | ms-sql-m          | 1434/tcp, udp         | Microsoft SQL Monitor                         |
        | pptp              | 1723/tcp, udp         | Pptp                                          |
        | nfs               | 2049/tcp, udp         | Network File System                           |
        | eklogin           | 2105/tcp              | Kerberos encrypted rlogin                     |
        | rkinit            | 2108/tcp              | Kerberos remote kinit                         |
        | kx                | 2111/tcp              | X over Kerberos                               |
        | kauth             | 2120/tcp              | Remote kauth                                  |
        | lyskom            | 4894/tcp              | LysKOM (conference system)                    |
        | sip               | 5060/tcp              | Session Initiation Protocol                   |
        | sip               | 5060/udp              | Session Initiation Protocol                   |
        | x11               | 6000-6063/tcp, udp    | X Window System                               |
        | irc               | 6667/tcp              | Internet Relay Chat                           |
    
    - Port scanning techniques

        + TCP scanning
            
            - Open TCP scanning methods
                
                + TCP connect / Full open scan
            
            - Stealth TCP scanning methods
                
                + Half-open scan
                
                + Inverse tcp flag scan
                    - Xmas scan
                    - FIN scan
                    - NULL scan
                    - Maimon scan
                
                + ACK flag probe scan
                    - TTL based scan
                    - Window scan
            
            - Third party and spoofed TCP scanning methods
                
                + IDLE/IPID header scan / Zombie scan
        
        + UDP scanning

            - ICMP port unreachable scan
            - RECVFROM() & WRITE() scan
        
        + SCTP scanning
            
            - SCTP INIT scan
            - SCTP COOKIE ECHO scan
        
        + SSDP & list scanning
        + IPv6 scanning
    
    - Port scanning using Ai
    - Service version discovery
    - Service version discovery using Ai
    
    - Nmap scan time reduction techniques
        
        + Omit non-critical test
        + Optimize timeing parameters
        + Separate & optimize UDP scans
        + Upgrade Nmap
        + Execute concurrent Nmap instance
        + Scan from favorable network location
        + Increase available bandwidth and CPU time

4. OS discovery

    - Banner grabbing
        
        + Active banner grabbing
        
        + Passive banner grabbing
            
            - Error messages
            - Sniffing network traffic
            - Page extension
    
    - Areas that determine OS

        + TTL - Time to live
        + Window size
        + DF Bit presense - Don't fragment
        + TOS - Type of service

        | OS/Device                               | Version/Details     | Protocol     | TTL        | Window Size     | DF Bit | TOS  |
        | --------------------------------------- | ------------------- | ------------ | ---------- | --------------- | ------ | ---- |
        | Windows XP-10/Server 2003-2008          | Modern              | ICMP/TCP/UDP | 128        | 65535, 65536    | 0/1    | 0x00 |
        | Windows 95/WfW/NT 3.51                  | Early               | TCP/UDP      | 32         | 8192            | 0      | 0x00 |
        | Windows 98/NT4 SP6+                     | Various             | ICMP/TCP     | 128        | 8192, 16384     | 0      | 0x00 |
        | Windows Vista/7/8/11                    | Modern              | All          | 128        | 65535, 524288   | 1      | 0x00 |
        | Windows NT 3.5/4.0                      | Early               | TCP/UDP      | 32         | 8192            | 0      | 0x00 |
        | Windows 11 (recent)                     | 24H2+               | All          | 128        | 524288, 1048576 | 1      | 0x00 |
        | Windows Server 2016-2022                | Datacenter          | All          | 128        | 65535, 262144   | 1      | 0x00 |
        | Linux 2.0.x/Red Hat 9/Android/macOS/iOS | Modern kernels      | ICMP/TCP     | 64         | 5840, 65535     | 1      | 0x00 |
        | Linux 2.2/2.4                           | Older kernels       | ICMP         | 255        | 32120, 65535    | 0/1    | 0x00 |
        | Linux 2.6+ kernels                      | Recent              | All          | 64         | 5840, 65535     | 1      | 0x00 |
        | Ubuntu 20.04-24.04                      | Desktop/Server      | All          | 64         | 65535, 29200    | 1      | 0x00 |
        | CentOS/RHEL 7-9                         | Enterprise          | All          | 64         | 65535, 87380    | 1      | 0x00 |
        | Solaris 2.5-2.8/SunOS 5.7               | Various             | ICMP/TCP     | 255/64     | 4128, 8192      | 1      | 0x00 |
        | Solaris 10-11                           | Modern              | ICMP/TCP/UDP | 255        | 65535, 32808    | 1      | 0x00 |
        | FreeBSD 3.4-4.0/OpenBSD 2.6/NetBSD      | Various             | ICMP         | 255        | 65535           | 1      | 0x00 |
        | FreeBSD 2.1/5                           | Various             | ICMP/TCP/UDP | 64         | 16384, 65535    | 0/1    | 0x00 |
        | FreeBSD 12-14                           | Modern              | All          | 64         | 65535, 131072   | 1      | 0x00 |
        | OpenBSD 7+                              | Recent              | ICMP         | 255        | 65535           | 1      | 0x00 |
        | AIX 3.2/4.1                             | Early               | ICMP         | 255        | 32768           | 0      | 0x00 |
        | AIX                                     | General             | TCP          | 60         | 32768           | 1      | 0x00 |
        | AIX 7.1-7.3                             | Modern              | TCP/UDP      | 60         | 32768, 65536    | 1      | 0x00 |
        | HP-UX 10-11                             | Various             | ICMP/TCP     | 255/64     | 32768, 65535    | 0/1    | 0x00 |
        | HP-UX 9-10                              | Early               | TCP/UDP      | 30         | 4096            | 0      | 0x00 |
        | Cisco/Juniper routers                   | Various             | ICMP         | 255/64/254 | 4128, 5840      | 0/1    | 0x00 |
        | Cisco IOS 15+                           | Enterprise routers  | ICMP/TCP     | 255        | 4128, 5840      | 0      | 0x00 |
        | Juniper JunOS 21+                       | Recent routers      | ICMP         | 64         | 65535           | 1      | 0x00 |
        | Irix 5-6.x                              | Various             | TCP/UDP/ICMP | 60/255     | 16384, 8760     | 1      | 0x00 |
        | OS/2                                    | TCP/IP 3.0          | General      | 64         | 8192            | 0      | 0x00 |
        | VMS/UCX/Multinet                        | Various             | TCP/UDP      | 128/64     | 65535           | 0      | 0x00 |
        | Ultrix 4.x                              | Various             | TCP/UDP/ICMP | 60/30/255  | 4096, 8192      | 0      | 0x00 |
        | BSD variants (DragonFly)                | Modern              | ICMP         | 64         | 65535           | 1      | 0x00 |
        | Tru64 UNIX                              | Various             | ICMP         | 255        | 65535           | 1      | 0x00 |
        | SCO Unix/OpenServer                     | Various             | TCP          | 30         | 4096            | 0      | 0x00 |
        | QNX                                     | Embedded/RTOS       | ICMP         | 128        | 16384           | 0/1    | 0x00 |
        | Embedded/IoT (some)                     | Generic             | All          | 255        | 5840, 8192      | 0/1    | 0x00 |
        | Printers (HP)                           | Networked           | ICMP         | 64         | 8192            | 0      | 0x00 |
        | Juniper routers                         | Recent              | ICMP         | 64         | 5840            | 1      | 0x00 |
        | iOS 15-18 (iPhone/iPad)                 | Apple mobile        | TCP/UDP      | 64         | 65535, 262144   | 1      | 0x00 |
        | macOS Ventura-Sonoma                    | 13-14+              | All          | 64         | 65535, 262144   | 1      | 0x00 |
        | Android 12-15                           | Google/Samsung      | TCP/UDP      | 64         | 65535, 524288   | 1      | 0x00 |
        | Raspberry Pi OS                         | Debian-based        | All          | 64         | 65535           | 1      | 0x00 |
        | pfSense/OPNsense                        | Firewall appliances | ICMP/TCP     | 64         | 65535           | 1      | 0x00 |
        | SonicWall firewalls                     | TZ/NSa series       | ICMP         | 255        | 5840            | 0      | 0x00 |
        | MikroTik RouterOS                       | 6.x-7.x             | ICMP/TCP     | 255        | 65535           | 1      | 0x00 |
        | Ubiquiti UniFi                          | Dream Machine/APs   | ICMP         | 64         | 65535           | 1      | 0x00 |
        | Aruba/Cisco Meraki                      | Wireless APs        | ICMP         | 64/255     | 5840, 65535     | 1      | 0x00 |
        | VoIP phones (Cisco/Yealink)             | SIP devices         | UDP          | 64/128     | 8192            | 0      | 0x00 |
        | Smart TVs (Samsung/LG)                  | Android WebOS       | TCP/UDP      | 64         | 65535           | 1      | 0x00 |
        | Xbox Series X/S                         | Gaming console      | All          | 64         | 65535, 131072   | 1      | 0x00 |
        | PlayStation 5                           | Gaming console      | All          | 64         | 65535           | 1      | 0x00 |
    
    - OS discovery using wireshark
    - OS discovery using Nmap scripting engine (NSE)
    - OS discovery using Unicornscan
    - OS discovery using IPv6 fingerprinting
    - OS discovery using Ai
    - Network scanning automation using Ai

5. Scanning beyond IDS & firewalls

    - Packet fragmentation
    - Source routing
    - Source port manipulation
    - IP address decoy
    - IP address spoofing
    - MAC address spoofing
    
    - Creating custom packets
        
        + Colasoft Packet Builder
    
    - Randomizing host order
    - Bad checksum
    
    - Proxy server
        
        + Whay attacker use proxy servers ?
        + Free proxy servers
        + How proxy servers works ?
        + Proxy chaining
        
        + Proxy tools
            
            - Proxy switcher
            - CyberGhost VPN
            - Burpsuite
            - Tor
            - Hotspot shield
            - Proxifier
            - IPRoyal Residential Proxy
    
    - Anonymizers
        
        + Why use anonymizers ?
        + Types - Networked, Single-point anonymizers
        
        + Tools
            
            - Whonix
            - Psiphon
            - TunnelBear
            - Invisible internet project (I2P)
            - Bright data proxy API
        
        + Censorship circumvention tools
            
            - AstrillVPN
            - Tails OS

6. Network scanning countermeasures - Ping sweep, Port, Banner grabbing, IP spoofing, SYN flooding countermeasures

    - IP spoofing detection techniques

        + Direct TTL Probes
        + IP identification number
        + TCP flow control method
    
    - IP spoofing countermeasures

        + Avoid trust relationship
        + Use firewall & filtering mechanism
        + Use random initial sequence number
        + Ingress filtering
        + Egress filtering
        + Use encryption
    
    - Scanning detection & prevension tools

        + ExtraHop
        + Splunk enterprise security
        + Scanlogd
        + Vectra Detect
        + IBM security Qradar XDR
        + Cynet 360 AutoXDR