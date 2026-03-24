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
