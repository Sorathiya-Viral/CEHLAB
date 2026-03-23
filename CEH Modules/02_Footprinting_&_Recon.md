# Footprinting & Reconnaissance

1. Footprinting concepts

    - Reconnaissance/Footprinting - Passive, Active
    - Information obtained in footprinting - Organization, Network, Systems information
    - Objectives of footprinting

    - Footprinting threats

        + Social engineering
        + System & network attacks
        + Information leakage
        + Privacy loss
        + Corporate espionage
        + Business loss
    
    - Footprinting techniques

        + Active
            
            - Footprinting through search engines
                
                + Google dorking
                + Advance google dorking techniques
                + Google hacking database
                + Shodan search engine
                + Multiple search engine across surface, deep, dark web
            
            - Footprinting through internet research services
                
                + People search service
                + Financial services and job sites
                + Archive.org database
                + Wayback machine
                + Competitive intelligence and business profile sites - opencorporates
                + Group, forums & blogs
                + Dark/Deep web searching tools
                + Public source-code repositories
                + ORM - online reputation management - mention
                + Google alerts, earth, finance, groups
            
            - Footprinting through social networking sites
                
                + Social media sites
                + Social network graphs
            
            - Whois footprinting
                
                + Whois lookup
                + IP geolocation lookup
        
        + Passive

            - DNS footprinting
                
                + DNS interrogation
                + Reverse dns lookup
            
            - Network & email footprinting
                
                + Traceroute
                + Track email communication
            
            - Social engineering
                
                + Eavesdropping
                + Shoulder surfing
                + Dumpster diving
                + Impersonation
            
            - Advance tools & Ai
                
                + Maltego
                + Recon-ng
                + FOCA
                + OSINT framework
                + Advance automation recon script using Ai

2. Footprinting through search engines (Passive reconnaissance)

    - Advance google hacking techniques / Google dorking

        + Google dorking using operators

            | Operator                      | Description                                   |
            |-------------------------------|-----------------------------------------------|
            | "exact phrase"                | Match exact multi-word string                 |
            | site:                         | Restrict results to a domain or host          |
            | filetype:                     | Find files by extension                       |
            | ext:                          | Alias for filetype:                           |
            | intitle:                      | Term appears in page title                    |
            | allintitle:                   | All terms must appear in title                |
            | inurl:                        | Term appears in the URL                       |
            | allinurl:                     | All terms must appear in URL                  |
            | intext:                       | Term appears in page body text                |
            | allintext:                    | All terms must appear in body text            |
            | inanchor:                     | Term appears in anchor (link) text            |
            | allinanchor:                  | All terms must appear in anchor text          |
            | - (minus)                     | Exclude results containing a term             |
            | OR / \|                       | Logical OR between terms                      |
            | * (wildcard)                  | Placeholder for unknown word(s)               |
            | .. (range)                    | Numeric range (e.g., 2010..2020)              |
            | AROUND(X)                     | Proximity search — terms within X words       |
            | before:                       | Pages before a date (YYYY or YYYY-MM-DD)      |
            | after:                        | Pages after a date (YYYY or YYYY-MM-DD)       |
            | cache:                        | Show Google’s cached version of a page        |
            | link:                         | Find pages linking to a URL (limited)         |
            | related:                      | Find sites similar to a URL                   |
            | info:                         | Google’s info page for a URL                  |
            | source:                       | Restrict to a news source (News search)       |
            | maps:                         | Show map results for a location query         |
            | movie:                        | Search for movie info/showtimes               |
            | stocks:                       | Lookup stock symbols/info                     |
            | define:                       | Show definitions for a word                   |
            | weather:                      | Quick weather for a location                  |
            | intitle:"index of"            | Find directory listings (exposed folders)     |
            | inurl:"/admin"                | URLs containing /admin (admin panels)         |
            | inurl:login                   | Login pages or forms                          |
            | inurl:wp-admin                | WordPress admin pages                         |
            | inurl:"phpinfo.php"           | Exposed phpinfo pages                         |
            | inurl:"?id="                  | Parameterized URLs (possible vuln)            |
            | inurl:"php?id="               | PHP pages with query id parameter             |
            | intitle:"phpinfo()"           | Exposed PHP info output pages                 |
            | filetype:env                  | Environment files (often contain secrets)     |
            | filetype:sql                  | SQL dumps / DB exports                        |
            | filetype:log                  | Exposed log files                             |
            | filetype:bak                  | Backup files                                  |
            | filetype:pem                  | Certificates / private keys                   |
            | filetype:crt                  | Certificate files                             |
            | filetype:ini                  | Configuration files                           |
            | filetype:conf                 | Configuration files                           |
            | ext:git                       | Exposed .git repositories                     |
            | ext:log                       | Exposed log files (alias usage)               |
            | ext:sql                       | Database dump files (alias usage)             |
            | ext:env                       | Environment files (alias usage)               |
            | "password" filetype:txt       | Plaintext password lists                      |
            | intext:"api_key"              | Pages exposing API keys                       |
            | intext:"access_token"         | Pages exposing access tokens                  |
            | intext:"aws_access_key_id"    | AWS keys exposed in text                      |
            | "workspace.xml"               | IDE/project files that may contain creds      |
            | "passwd"                      | References to passwd or password files        |
            | "index of" +passwd            | Directory listings containing passwd files    |

        + Google hacking database (GHDB) queries
        + What attacker can achieve ?
    
    - Advance google hacking techniques / Google dorking using Ai
    - Google hacking databse (GHDB) by Exploit database

        + FTP & VPN dorks

    - Shodan search engine
    - Other techniques

        + Google advance search
        + Advance image search
        + Reverse image search
        + Video search engines
        + Meta search engines
        + FTP search engines
        + IoT search engines

3. Footprinting through internet research services (Passive reconnaissance)

    - Top level domains (TLDs) & sub-domains
        
        + Netcraft
        + DNSdumpster
        + Pentest-tools
        + Sublist3r
    
    - Extracting website information from archive.org / Wayback machine
        
        + Photon.py
    
    - People search services

        + Spokeo
        + Intelius
        + Pipl

    - Job sites

        + Dice
        + LinkedIn
        + Glassdoor
    
    - Dark web footprinting

        + Tor browser
        + Tor network
        + ExoneraTor
        + WWW virtual library
    
    - Advance dark web search parameters and queries
    - Determine operating system

        + Netcraft
        + Shodan
        + Censys
    
    - Competitive intelligence gathering

        + Sources of competitive intelligence

            1. Company website & employment ads
            2. Search engines & online database
            3. Press releases & annual reports
            4. Trade journals, conderences & newspapers
            5. Patent & trademarks
            6. Social engineering employees
            7. Product catalog and retail outlets
            8. Analyst & regulatory reports
            9. Customer & vendor interviews
            10. Agent, distributors & suppliers
        
        + Information resource sites

            1. EDGAR database
            2. D&B hoovers
            3. LexisNexis
            4. Business Wire
            5. Factiva
            6. Market Watch
            7. The Wall Street Transcript
            8. Euromonitor
            9. Experian
            10. The Search Monitor
            11. USPTO
            12. SEMRush
            13. ABI/INFORM Global
            14. SimilarWeb
            15. SERanking

4. Footprinting through social networking sites (Passive reconnaissance)

    - Social networking sites people search services

        + LinkedIn
        + Instagram
        + Facebook
        + Snapchat
        + Telegram
        + Twitter

    - Email harvesting

        + The Harvester
    
    - Analyze target social media presense

        + BuzzSumo
        + Google trend
        + Hashatit
    
    - Tools

        + Sherlock
        + Social searcher

5. Whois footprinting (Passive reconnaissance)
    
    - Models

        + Thick whois
        + Thin whois
        + Decentralized whois

    - Whois lookup

        + Regional internet registeries (RIRs)

            | RIRs     | Region                                         | Established      |
            |----------|------------------------------------------------|------------------|
            | ARIN     | North America                                  | 1997             |
            | RIPE NCC | Europe, Middle East, and parts of Central Asia | 1992             |
            | APNIC    | Asia Pacific                                   | 1993             |
            | LACNIC   | Latin America & Caribbean                      | 2002             |
            | AFRINIC  | Africa                                         | 2004             |
        
        + Tools

            - Domaintools
            - MxToolBox
        
    - IP geolocation information

        + IP2Location

6. DNS footprinting (Active reconnaissance)

    - DNS records

        | DNS Record Type                   | Description                                                                               |
        |-----------------------------------|-------------------------------------------------------------------------------------------|
        | A (Address Record)                | Maps a domain name to an IPv4 address.                                                    |
        | AAAA (IPv6 Address Record)        | Maps a domain name to an IPv6 address.                                                    |
        | CNAME (Canonical Name Record)     | Alias of one domain name to another.                                                      |
        | MX (Mail Exchange Record)         | Directs email to the correct mail server for a domain.                                    |
        | TXT (Text Record)                 | Stores text information related to a domain, often for verification (e.g., SPF, DKIM).    |
        | NS (Name Server Record)           | Specifies authoritative name servers for a domain.                                        |
        | PTR (Pointer Record)              | Maps an IP address to a domain name (used for reverse DNS lookups).                       |
        | SRV (Service Record)              | Specifies the location of specific services, including hostname and port.                 |
        | SOA (Start of Authority Record)   | Indicates the start of a DNS zone and provides administrative information.                |
        | NAPTR (Naming Authority Pointer)  | Facilitates the translation of URIs into a more usable form.                              |
        | DS (Delegation Signer Record)     | Used in DNSSEC (DNS Security Extensions) to secure delegations.                           |
        | DNSKEY (DNS Key Record)           | Holds a public key used to verify DNSSEC signatures.                                      |
        | RRSIG (Resource Record Signature) | Contains a digital signature for a DNSSEC-secured DNS record.                             |
        | NSEC (Next Secure Record)         | Provides proof of nonexistence of a domain name in DNSSEC.                                |
        | NSEC3 (Next Secure Record 3)      | An improved version of NSEC, adds hashing for better security in DNSSEC.                  |
        | TLSA (TLS Authentication Record)  | Used to specify certificates used in DNS-Based Authentication of Named Entities (DANE).   |
        | RP                                | Responsible person                                                                        |
        | HINFO                             | Host information record includes CPU type & OS                                            |
    
    - DNS lookup
    - Reverse dns lookup
    - DNS lookup/Reverse lookup using Ai
    - Tools

        + SecurityTrails
        + Fierce
        + dnsrecon
        + MxToolBox

7. Network & email footprinting (Active reconnaissance)

    - Network range lookup
    - Traceroute & Analysis - ICMP, TCP, UDP
    
    - Track email communication

        + What can hacker get ?

            - Recipient's system ip address
            - Geolocation
            - Email received and read
            - Read duration
            - Proxy detection
            - Links
            - OS & browser information
            - Forward email
            - Device type
            - Path travelled

            - Email header

                + Sender's mail server
                + Date & time of receipt by the originator's email servers
                + Authentication system used by the sender's mail server
                + Date & time of sending the message
                + A unique number assigned by mx.google.com to identify the message
                + Sender's full name
                + Sender's ip address & address from which message was sent
    
    - Tools

        + NetScanTools Pro
        + PingPlotter
        + Nmap
        + Wireshark
        + Tracert
        + Traceroute
        + eMailTrackerPro
        + IP2Location's email header tracer

8. Footprinting through social engineering (Active reconnaissance)

    - Techniques
        + Eavesdropping
        + Shoulder surfing
        + Dumpster diving
        + Impersonation
    
    - Social engineering via social media

9. Advance tools & Ai automationm (Active reconnaissance)

    - Tools

        + Maltego
        + Recon-ng
        + FOCA
        + Subfinder
        + OSINT framework
        + Recon-Dog
        + BillCipher
        + Sudomy
        + theHarvester
        + whatweb
        + Reccoon
        + Orb
        + Web Check
        + OSINT.sh

    - Ai Tools

        + Taranis Ai
        + OSS insight
        + DorkGPT
        + DorkGenius
        + Google word sniper
        + Cylect.io
        + ChatPDF
        + Bardeen.ai
        + DarkGPT
        + PenLink cobwebs
        + Explore Ai
        + AnyPicker

    - Advance automation script using Ai

10. Footprinting Countermeasures