# System Hacking

1. Gaining access

    - Cracking password
        
        + Microsoft authentication
            - Security account manager (SAM) database - How hash passwords stored in windows SAM ?
            - NTLM authentication process - Challenge-response
            - Kerberos authentication
                + Key distribution center (KDC) - Authentication server (AS), Ticket granting server (TGS), Ticket granting ticket (TGT)
                + Application server
        
        + Types of password attacks
            - Non-electronic
                + Social engineering
                + Shoulder surfing
                + Dumpster diving
            
            - Active online
                + Dictionary attacks
                + Brute-force attacks
                + Rule-based attacks - Hybrid & Syllable attack
                + Password spraying attack
                + Mask attack - hashcat
                
                + Password guessing
                    - Manual password-cracking algorithm
                    - Default passwords
                        + fortypoundhead.com
                        + cirt.net
                        + routerpasswords.com
                        + default-password.info
                        + 192-168-1-1ip.mobi
                
                + Trojans / Spyware / Keyloggers
                + Hash injection attacks
                + Pass-the-hash (PtH) attack (credential theft & use) - `Mimikatz`
                    + Overpass-the-hash (OPtH) attack
                    + Pass-the-ticket attach
                
                + LLMNR/NBT-NS poisoning using responder
                    - Detection tools - Vindicate, Respounder, Got-responded
                
                + Internal monologue attack
                
                + Crackng kerberos password
                    - AS-REP roasting / Cracking TGT
                        + Prerequisites - Absense of kerberos pre-authentication, Domain controller access, optional domain account
                    - Kerberosting / Cracking TGS
                
                + Pass-the-ticket attack using Mimikatz
                + NTLM relay attack
                + SSH brute-force attack
                + Combinator attack
                + Fingerprint attack
                + PRINCE attack
                + Toggle-case attack
                + Markov-chain attack
                + GPU-based attack
                + SMB attack
            
            - Passive online - Wire-sniffing, MITM, Relay attacks
            
            - Offline
                + Rainbow table attack
                    - Rainbow table
                    - Pre-Computed hashes
                        + Countermeasures technique - Password salting mechanism
                    - Compare the hashes
                    - Tools to create rainbow tables - rtgen
                + Distributed network attack
                    - DNA server interface module
                    - DNA client interface module
        
        + Password recovery tools
            - Elcomsoft distributed password recovery
            - Passware kit forensic
            - hashcat
            - PCUnlocker
            - Lazesoft recover my password
            - Passper WinSenior
        
        + Password spraying tools
            - thc-hydra
            - Metasploit
            - Rubeus
            - adfsbrute
            - CrackMapExec

        + Tools to extract password hashes
            - pwdump7
            - Mimikatz
            - DSInternals
            - hashcat
            - PyCrack

        + Password cracking tools
            - John the ripper
            - thc-hydra
            - LOphtCrack
            - RainbowCrack
            - hashID
            - Patator
            - Brutus
            - BruteX
            - Secure shell bruteforcer
    
    - Vulnerability exploitation

        + Steps
            1. Identify vulnerability
            2. Determine risk associated with the vulnerability
            3. Determine capability of vulnerability
            4. Develop / Choose / modify exploit
            5. Select method for delivering - local, remote
            6. Generate & deliver payload
            7. Gain remote access
            8. PoC development
        
        + Exploit sites
            - Exploit-DB
            - VulDB
            - OSV
            - MITRE CVE
        
        + Windows exploit suggester - next generation (WES-NG)

        + Metasploit framework
            + Metasploit architecture
                - Libraries
                    + Rex
                        - Protocol tools
                    + Framework-Core
                    + Framework-Base    
                        - Custom plug-ins
                        - Interfaces
                            + msfconsole
                            + msfvenom
                            + msfrpc
                            + msfrpcd
                            + Armitage
                        - Modules
                            + Auxiliary
                            + Encoders
                                - Functions - Obfuscation, Bypass signature detection, Polymorphism
                            + Evasion
                            + Exploits
                            + NOPs
                            + Payloads - Singles, Stagers, Stages
                            + Post / Post-exploitation
                                - Important modules - Windows gather, Linux gather, Network pivoting modules
        
        + Important metasploit moduels

            | ### | Module path                                             | Type / Typical use                                                                |
            |-----|---------------------------------------------------------|-----------------------------------------------------------------------------------|
            | 001 | exploit/multi/handler                                   | Exploit — generic payload handler (multi/handler)                                 |
            | 002 | exploit/windows/smb/ms17_010_eternalblue                | Exploit — EternalBlue SMB RCE                                                     |
            | 003 | exploit/windows/smb/psexec                              | Exploit — authenticated remote command execution via SMB (PsExec)                 |
            | 004 | auxiliary/scanner/ssh/ssh_login                         | Auxiliary — brute-force/credential testing for SSH                                |
            | 005 | auxiliary/scanner/smb/smb_version                       | Auxiliary — SMB version/fingerprint scanner                                       |
            | 006 | auxiliary/scanner/http/http_version                     | Auxiliary — HTTP server/version fingerprinting                                    |
            | 007 | payload/windows/meterpreter/reverse_tcp                 | Payload — Windows Meterpreter reverse TCP                                         |
            | 008 | payload/windows/meterpreter/reverse_https               | Payload — Windows Meterpreter reverse HTTPS                                       |
            | 009 | payload/linux/x86/meterpreter/reverse_tcp               | Payload — Linux Meterpreter reverse TCP                                           |
            | 010 | post/windows/gather/credentials/windows_autologin       | Post — gather stored Windows credentials                                          |
            | 011 | post/windows/manage/persistence                         | Post — establish persistence on Windows                                           |
            | 012 | post/multi/gather/enum_chrome                           | Post — extract Chrome credentials/bookmarks (example multi/gather)                |
            | 013 | auxiliary/scanner/http/dir_scanner                      | Auxiliary — directory brute-force / discovery                                     |
            | 014 | auxiliary/scanner/http/http_login                       | Auxiliary — web login brute-force                                                 |
            | 015 | exploit/multi/browser/adobe_flash_hack                  | Exploit — client-side browser exploits (representative)                           |
            | 016 | exploit/windows/smb/ms08_067_netapi                     | Exploit — MS08-067 (legacy but common example)                                    |
            | 017 | exploit/unix/ftp/vsftpd_234_backdoor                    | Exploit — vsftpd backdoor (classic)                                               |
            | 018 | auxiliary/scanner/rdp/rdp_scanner                       | Auxiliary — RDP service scanning/fingerprinting                                   |
            | 019 | auxiliary/scanner/smtp/smtp_enum                        | Auxiliary — SMTP user enumeration                                                 |
            | 020 | auxiliary/scanner/mysql/mysql_version                   | Auxiliary — MySQL version and auth checks                                         |
            | 021 | exploit/multi/http/struts_dmi_rce                       | Exploit — representative widely used web RCE (Struts-like)                        |
            | 022 | post/windows/gather/hashdump                            | Post — dump Windows SAM/hash database                                             |
            | 023 | auxiliary/scanner/imap/imap_login                       | Auxiliary — IMAP credential brute-force                                           |
            | 024 | exploit/linux/samba/trans2open                          | Exploit — Samba/trans2/related RCE (representative)                               |
            | 025 | auxiliary/scanner/snmp/snmp_enum                        | Auxiliary — SNMP enumeration                                                      |
            | 026 | encoder/x86/shikata_ga_nai                              | Encoder — common payload encoder                                                  |
            | 027 | exploit/windows/http/icecast_header_exec                | Exploit — example HTTP service exploit (representative)                           |
            | 028 | exploit/multi/ftp/proftpd_modcopy_exec                  | Exploit — ProFTPD mod_copy RCE (example)                                          |
            | 029 | auxiliary/server/socks_proxy                            | Auxiliary — run SOCKS proxy for pivoting                                          |
            | 030 | exploit/multi/http/tomcat_jsp_upload_bypass             | Exploit — Apache/Tomcat upload/RCE patterns                                       |
            | 031 | post/linux/gather/enum_linux                            | Post — common Linux enumeration (example multi)                                   |
            | 032 | auxiliary/scanner/redis/redis_unauth_exec               | Auxiliary — Redis unauthenticated checks/exploitation                             |
            | 033 | exploit/windows/smb/eternalromance                      | Exploit — other SMB-family exploits (representative)                              |
            | 034 | exploit/multi/http/wordpress_auth_bypass                | Exploit — WordPress plugin/core RCE/auth bypass (representative)                  |
            | 035 | auxiliary/scanner/ftp/anonymous_login                   | Auxiliary — check anonymous FTP access                                            |
            | 036 | auxiliary/scanner/portscan/tcp                          | Auxiliary — TCP port scanner                                                      |
            | 037 | post/multi/manage/autoroute                             | Post — create routes/pivoting through sessions                                    |
            | 038 | post/windows/gather/enum_logged_on_users                | Post — enumerate logged-on users                                                  |
            | 039 | exploit/windows/local/ms16_032_token_impersonation      | Exploit — local privilege escalation (example)                                    |
            | 040 | exploit/multi/mysql/mysql_payload_exec                  | Exploit — MySQL-related payload execution (representative)                        |
            | 041 | auxiliary/scanner/http/vhosts                           | Auxiliary — virtual host discovery                                                |
            | 042 | exploit/windows/smb/execute_cmd_via_wmi                 | Exploit/auxiliary — remote command via WMI/WinRM (representative)                 |
            | 043 | auxiliary/scanner/http/dir_scanner_modsec_bypass        | Auxiliary — directory discovery with evasion variants                             |
            | 044 | post/windows/manage/enable_rdp                          | Post — enable RDP for lateral access                                              |
            | 045 | exploit/multi/handler (alias)                           | Exploit — commonly referenced handler entry (same as #1)                          |
            | 046 | auxiliary/scanner/ssh/ssh_version                       | Auxiliary — SSH version/fingerprint scanner                                       |
            | 047 | auxiliary/scanner/http/sitemap                          | Auxiliary — sitemap discovery / crawling                                          |
            | 048 | exploit/multi/misc/java_deserialization_rce             | Exploit — Java deserialization RCE families (representative)                      |
            | 049 | post/linux/manage/ssh_keys                              | Post — collect/add SSH keys for persistence                                       |
            | 050 | auxiliary/scanner/netbios/nbname                        | Auxiliary — NetBIOS name scanning/enumeration                                     |
            | 051 | auxiliary/scanner/http/nikto                            | Auxiliary — run Nikto web scanner                                                 |
            | 052 | auxiliary/scanner/http/dir_bruteforce                   | Auxiliary — directory brute-force (alternate)                                     |
            | 053 | auxiliary/scanner/http/robots_txt                       | Auxiliary — check robots.txt for disclosure                                       |
            | 054 | auxiliary/scanner/http/headers                          | Auxiliary — HTTP header fingerprinting                                            |
            | 055 | auxiliary/scanner/http/trace                            | Auxiliary — HTTP TRACE method testing                                             |
            | 056 | auxiliary/scanner/http/options                          | Auxiliary — HTTP OPTIONS method testing                                           |
            | 057 | auxiliary/scanner/ftp/ftp_version                       | Auxiliary — FTP version fingerprinting                                            |
            | 058 | auxiliary/scanner/ftp/ftp_login                         | Auxiliary — FTP credential brute-force                                            |
            | 059 | auxiliary/scanner/mssql/mssql_login                     | Auxiliary — MSSQL credential brute-force                                          |
            | 060 | auxiliary/scanner/mssql/mssql_version                   | Auxiliary — MSSQL version detection                                               |
            | 061 | auxiliary/scanner/oracle/oracle_version                 | Auxiliary — Oracle DB version detection                                           |
            | 062 | auxiliary/scanner/postgres/postgres_login               | Auxiliary — PostgreSQL credential checks                                          |
            | 063 | auxiliary/scanner/http/wordpress_scanner                | Auxiliary — WordPress discovery/scanning                                          |
            | 064 | auxiliary/scanner/http/joomla_version                   | Auxiliary — Joomla version detection                                              |
            | 065 | auxiliary/scanner/http/struts2_content_type_ognl        | Auxiliary — detect Struts2 vuln attempts                                          |
            | 066 | auxiliary/scanner/http/ssl                              | Auxiliary — SSL/TLS version and cert checks                                       |
            | 067 | auxiliary/scanner/ssl/openssl_heartbleed                | Auxiliary — Heartbleed check (legacy)                                             |
            | 068 | auxiliary/scanner/http/http_put                         | Auxiliary — check HTTP PUT upload allowed                                         |
            | 069 | auxiliary/scanner/http/shellshock                       | Auxiliary — Shellshock detection/scanner                                          |
            | 070 | auxiliary/scanner/http/wordpress_login_enum             | Auxiliary — WordPress login enumeration                                           |
            | 071 | auxiliary/scanner/smb/smb_login                         | Auxiliary — SMB credential testing                                                |
            | 072 | auxiliary/scanner/smb/smb_enumshares                    | Auxiliary — enumerate SMB shares                                                  |
            | 073 | auxiliary/scanner/smb/smb_ms17_010                      | Auxiliary — scan for MS17-010 vulnerability                                       |
            | 074 | auxiliary/scanner/smb/psexec_ms17_010                   | Auxiliary — check for psexec/MS17-010 exploitability                              |
            | 075 | auxiliary/scanner/smtp/smtp_open_relay                  | Auxiliary — test SMTP open relay                                                  |
            | 076 | auxiliary/scanner/smtp/smtp_version                     | Auxiliary — SMTP server version fingerprint                                       |
            | 077 | auxiliary/scanner/http/wordpress_upload                 | Auxiliary — test WP file upload vectors                                           |
            | 078 | auxiliary/scanner/http/struts2_showcase                 | Auxiliary — Struts2 module scanner                                                |
            | 079 | auxiliary/scanner/http/putdelscanner                    | Auxiliary — test PUT/DELETE methods broadly                                       |
            | 080 | auxiliary/scanner/ssh/ssh_enumusers                     | Auxiliary — SSH user enumeration                                                  |
            | 081 | auxiliary/scanner/ssh/ssh_login_pubkey                  | Auxiliary — test SSH public-key auth                                              |
            | 082 | auxiliary/scanner/ssl/ssl_version                       | Auxiliary — TLS/SSL version probe                                                 |
            | 083 | auxiliary/scanner/voip/sip_scanner                      | Auxiliary — SIP/VoIP enumeration                                                  |
            | 084 | auxiliary/scanner/http/generic_find                     | Auxiliary — generic web content find/search                                       |
            | 085 | auxiliary/scanner/http/http_screenshot                  | Auxiliary — capture webpage screenshots                                           |
            | 086 | auxiliary/scanner/http/cookie_tamper                    | Auxiliary — test cookie handling/tampering                                        |
            | 087 | auxiliary/scanner/dns/dns_enum                          | Auxiliary — DNS enumeration                                                       |
            | 088 | auxiliary/scanner/dns/dns_bruteforce                    | Auxiliary — DNS brute-force subdomain discovery                                   |
            | 089 | auxiliary/scanner/netbios/nbname                        | Auxiliary — NetBIOS name enumeration (alt)                                        |
            | 090 | auxiliary/scanner/netbios/nbstat                        | Auxiliary — NetBIOS status enumeration                                            |
            | 091 | auxiliary/scanner/imap/imap_version                     | Auxiliary — IMAP server version detection                                         |
            | 092 | auxiliary/scanner/kerberos/kerb_login                   | Auxiliary — Kerberos auth testing                                                 |
            | 093 | auxiliary/scanner/ike/ike_version                       | Auxiliary — IKE/IPsec fingerprinting                                              |
            | 094 | auxiliary/scanner/http/saml_enabled                     | Auxiliary — detect SAML endpoints/config                                          |
            | 095 | auxiliary/scanner/http/proxy_scanner                    | Auxiliary — detect open HTTP proxies                                              |
            | 096 | auxiliary/scanner/telnet/telnet_login                   | Auxiliary — Telnet credential testing                                             |
            | 097 | auxiliary/scanner/smb/smb_enumusers                     | Auxiliary — enumerate users via SMB                                               |
            | 098 | auxiliary/scanner/smb/smb_enumdomains                   | Auxiliary — enumerate domain controllers                                          |
            | 099 | auxiliary/scanner/rdp/rdp_login                         | Auxiliary — RDP credential checking                                               |
            | 100 | auxiliary/scanner/rdp/rdp_version                       | Auxiliary — RDP version/fingerprint                                               |
            | 101 | auxiliary/scanner/snmp/snmp_login                       | Auxiliary — SNMP community string checks                                          |
            | 102 | auxiliary/scanner/snmp/snmp_login_default               | Auxiliary — test default SNMP community strings                                   |
            | 103 | auxiliary/scanner/mysql/mysql_login                     | Auxiliary — MySQL credential brute-force                                          |
            | 104 | auxiliary/scanner/oracle/oracle_login                   | Auxiliary — Oracle DB credential testing                                          |
            | 105 | auxiliary/scanner/http/aspnet_debug                     | Auxiliary — detect ASP.NET debug endpoints                                        |
            | 106 | auxiliary/scanner/http/trace_http                       | Auxiliary — HTTP TRACE diagnostics (alt)                                          |
            | 107 | auxiliary/scanner/http/http_put_upload                  | Auxiliary — attempt HTTP PUT upload                                               |
            | 108 | auxiliary/scanner/minecraft/minecraft_version           | Auxiliary — Minecraft server version probe                                        |
            | 109 | auxiliary/scanner/netcraft/netcraft_lookup              | Auxiliary — Netcraft service lookup                                               |
            | 110 | auxiliary/scanner/proxy/open_proxy_check                | Auxiliary — check for open proxies                                                |
            | 111 | auxiliary/scanner/http/vulnscan                         | Auxiliary — generic web vuln scanning driver                                      |
            | 112 | auxiliary/scanner/http/options_scanner                  | Auxiliary — test many HTTP methods                                                |
            | 113 | exploit/multi/local/keyboard_hook_priv_esc              | Exploit — local privilege escalation example                                      |
            | 114 | exploit/multi/handler_reverse_http                      | Exploit — alternate reverse HTTP handler                                          |
            | 115 | exploit/multi/handler_reverse_https                     | Exploit — alternate reverse HTTPS handler                                         |
            | 116 | exploit/unix/irc/unreal_ircd_backdoor                   | Exploit — UnrealIRCd backdoor RCE                                                 |
            | 117 | exploit/windows/local/ms10_015_kmixer                   | Exploit — local Windows LPE example                                               |
            | 118 | exploit/windows/local/ms10_015_wmi                      | Exploit — local WMI-related LPE (example)                                         |
            | 119 | exploit/windows/browser/ie_cbutton_uaf                  | Exploit — IE client-side UAF (representative)                                     |
            | 120 | exploit/multi/http/struts2_namespace_ognl               | Exploit — Struts2 OGNL RCE (variant)                                              |
            | 121 | exploit/linux/local/dirtycow                            | Exploit — Dirty COW local privilege escalation                                    |
            | 122 | exploit/multi/http/jenkins_script_console_rce           | Exploit — Jenkins script console RCE                                              |
            | 123 | exploit/multi/http/jenkins_cli_exec                     | Exploit — Jenkins CLI execution vector                                            |
            | 124 | exploit/multi/http/thinkphp_rce                         | Exploit — ThinkPHP RCE families                                                   |
            | 125 | exploit/linux/http/php_fpm_rce                          | Exploit — PHP-FPM RCE examples                                                    |
            | 126 | exploit/multi/http/atlassian_confluence_rce             | Exploit — Confluence RCE families                                                 |
            | 127 | exploit/multi/http/sonatype_nexus_rce                   | Exploit — Nexus RCE examples                                                      |
            | 128 | exploit/multi/http/phpmyadmin_piwik                     | Exploit — phpMyAdmin/phpMyAdmin-related RCEs                                      |
            | 129 | exploit/multi/http/drupalgeddon2                        | Exploit — Drupalgeddon2 RCE                                                       |
            | 130 | exploit/windows/http/joomla_component_rce               | Exploit — Joomla component RCE families                                           |
            | 131 | exploit/multi/http/openssl_padding_oracle               | Exploit — SSL/TLS padding oracle example                                          |
            | 132 | exploit/multi/http/strapi_rce                           | Exploit — Strapi RCE variant                                                      |
            | 133 | exploit/multi/http/uuid_jboss_jmx_rce                   | Exploit — JBoss/JMX RCE example                                                   |
            | 134 | exploit/multi/http/php_cgi_arg_injection                | Exploit — PHP CGI arg injection RCE                                               |
            | 135 | exploit/multi/http/tomcat_mgr_deploy                    | Exploit — Tomcat manager JSP deploy RCE                                           |
            | 136 | exploit/multi/http/rails_yaml_rce                       | Exploit — Rails YAML deserialization RCE                                          |
            | 137 | exploit/multi/http/wordpress_revslider_rce              | Exploit — Slider Revolution RCE (WP plugin)                                       |
            | 138 | exploit/multi/http/axis2_module_rce                     | Exploit — Axis2 module RCE example                                                |
            | 139 | exploit/multi/http/elasticsearch_script_rce             | Exploit — Elasticsearch script RCEs                                               |
            | 140 | exploit/multi/http/jenkins_plugin_rce                   | Exploit — Jenkins plugin RCE families                                             |
            | 141 | post/multi/gather/enum_services                         | Post — enumerate services on compromised hosts                                    |
            | 142 | post/windows/gather/credentials/gather_cached_creds     | Post — gather cached Windows credentials                                          |
            | 143 | post/windows/gather/credentials/credential_collector    | Post — collect various creds from Windows                                         |
            | 144 | post/multi/gather/sshkey_scanner                        | Post — find SSH keys on compromised systems                                       |
            | 145 | post/multi/manage/socks_chain                           | Post — manage chained SOCKS pivoting                                              |
            | 146 | post/multi/manage/ssh_pivot                             | Post — SSH-based pivoting helper                                                  |
            | 147 | post/multi/gather/wlan                                  | Post — gather wireless configs (example)                                          |
            | 148 | post/windows/escalate/getsystem                         | Post — attempt getsystem / privilege escalation helpers                           |
            | 149 | post/windows/manage/migrate                             | Post — migrate Meterpreter to another process                                     |
            | 150 | auxiliary/server/browser_autopwn2                       | Auxiliary — legacy client-side autopwn server (collector)                         |
            | 151 | auxiliary/scanner/http/wordpress_xmlrpc_login           | Auxiliary — WP XML-RPC auth brute                                                 |
            | 152 | auxiliary/scanner/http/wordpress_users                  | Auxiliary — WP user enumeration                                                   |
            | 153 | auxiliary/scanner/http/joomla_users                     | Auxiliary — Joomla user enumeration                                               |
            | 154 | auxiliary/scanner/http/wordpress_plugins                | Auxiliary — detect WP plugins                                                     |
            | 155 | auxiliary/scanner/http/joomla_plugins                   | Auxiliary — detect Joomla extensions                                              |
            | 156 | auxiliary/scanner/http/svn_scanner                      | Auxiliary — detect exposed SVN repositories                                       |
            | 157 | auxiliary/scanner/http/git_scanner                      | Auxiliary — detect exposed Git repositories                                       |
            | 158 | auxiliary/scanner/http/uploads_scanner                  | Auxiliary — discover uploadable endpoints                                         |
            | 159 | auxiliary/scanner/http/struts_check                     | Auxiliary — generic Struts vulnerability probe                                    |
            | 160 | auxiliary/scanner/http/jboss_vulnscan                   | Auxiliary — JBoss related checks                                                  |
            | 161 | auxiliary/scanner/http/tomcat_mgr_bruteforce            | Auxiliary — Tomcat manager auth brute                                             |
            | 162 | auxiliary/scanner/http/coldfusion_scan                  | Auxiliary — ColdFusion fingerprinting                                             |
            | 163 | auxiliary/scanner/http/phpmyadmin_bruteforce            | Auxiliary — phpMyAdmin auth brute                                                 |
            | 164 | auxiliary/scanner/http/joomla_com_cache_injection       | Auxiliary — check Joomla cache injection                                          |
            | 165 | auxiliary/scanner/http/struts_payloads                  | Auxiliary — test Struts payloads                                                  |
            | 166 | auxiliary/scanner/http/webdav_scanner                   | Auxiliary — WebDAV method discovery                                               |
            | 167 | auxiliary/scanner/http/aspnet_version                   | Auxiliary — ASP.NET version detection                                             |
            | 168 | auxiliary/scanner/http/iis_shortname_audit              | Auxiliary — IIS short name disclosure                                             |
            | 169 | auxiliary/scanner/http/overlong_uri                     | Auxiliary — test overlong URI handling                                            |
            | 170 | auxiliary/scanner/http/header_injection                 | Auxiliary — detect header injection                                               |
            | 171 | auxiliary/scanner/http/put_upload_scanner               | Auxiliary — attempt PUT uploads broadly                                           |
            | 172 | auxiliary/scanner/http/options_fuzzer                   | Auxiliary — fuzz HTTP methods/options                                             |
            | 173 | auxiliary/scanner/http/scan_cms                         | Auxiliary — generic CMS detection                                                 |
            | 174 | auxiliary/scanner/http/cve_2020_5902_check              | Auxiliary — F5 BIG-IP CVE checks (example)                                        |
            | 175 | exploit/multi/http/f5_bigip_tmos_rce                    | Exploit — F5 TMOS arbitrary RCE families                                          |
            | 176 | exploit/multi/http/shellshock_cgi                       | Exploit — Shellshock CGI RCE variants                                             |
            | 177 | exploit/multi/http/jenkins_scriptler_exec               | Exploit — Jenkins Scriptler RCE variants                                          |
            | 178 | exploit/multi/http/rails_shooter                        | Exploit — Rails remote code exec variants                                         |
            | 179 | exploit/multi/http/thinkphp_5_rce                       | Exploit — ThinkPHP5 RCE variant                                                   |
            | 180 | exploit/multi/http/struts2_dmi_rce                      | Exploit — Struts2 DMI/OGNL RCE variants                                           |
            | 181 | exploit/multi/http/vbulletin_rce                        | Exploit — vBulletin RCE families                                                  |
            | 182 | exploit/multi/http/ibm_tririga_rce                      | Exploit — IBM Tririga RCE (example)                                               |
            | 183 | exploit/multi/http/wordpress_ajax_rce                   | Exploit — WP ajax endpoint RCE                                                    |
            | 184 | exploit/multi/http/phpmyadmin_poc_exec                  | Exploit — phpMyAdmin and related RCEs                                             |
            | 185 | exploit/multi/http/drupal_privilege_escalation          | Exploit — Drupal privilege / RCE variants                                         |
            | 186 | exploit/linux/http/apache_mod_cgi_rce                   | Exploit — Apache mod_cgi related RCE                                              |
            | 187 | exploit/linux/http/remote_code_exec_generic             | Exploit — generic web app RCE template                                            |
            | 188 | exploit/windows/iis/iis_isapi_logexec                   | Exploit — IIS ISAPI log exec variants                                             |
            | 189 | exploit/windows/http/asp_net_chunked_upload             | Exploit — ASP.NET chunked upload RCE variants                                     |
            | 190 | exploit/windows/smb/ms17_010_eternalromance             | Exploit — EternalRomance/EternalSynergy variants                                  |
            | 191 | exploit/windows/smb/ms09_050_smb2                       | Exploit — SMB-related RCE/LPE legacy variants                                     |
            | 192 | auxiliary/scanner/smb/psexec_py                         | Auxiliary — PsExec-style SMB exec check (alt)                                     |
            | 193 | exploit/windows/smb/ntlm_relay                          | Exploit/aux — NTLM relay related modules                                          |
            | 194 | exploit/windows/smb/lsa_secrets_dump                    | Exploit/post — LSA secrets extraction vectors                                     |
            | 195 | auxiliary/scanner/smb/smb_enumerauth                    | Auxiliary — enumerate SMB auth capabilities                                       |
            | 196 | auxiliary/scanner/mssql/mssql_ping                      | Auxiliary — MSSQL service discovery                                               |
            | 197 | auxiliary/scanner/mssql/mssql_payload_exec              | Auxiliary — MSSQL-based payload exec check                                        |
            | 198 | auxiliary/scanner/oracle/oracle_tns_ping                | Auxiliary — Oracle TNS listener checks                                            |
            | 199 | auxiliary/scanner/oracle/oracle_tns_listener_rce        | Auxiliary — TNS listener exploitation checks                                      |
            | 200 | auxiliary/scanner/riak/riak_info                        | Auxiliary — Riak info/fingerprint scanner                                         |
            | 201 | auxiliary/scanner/couchdb/couchdb_login                 | Auxiliary — CouchDB auth checks                                                   |
            | 202 | auxiliary/scanner/elasticsearch/es_version              | Auxiliary — ES version and info probe                                             |
            | 203 | exploit/multi/http/elasticsearch_rce                    | Exploit — Elasticsearch RCE families                                              |
            | 204 | auxiliary/scanner/memcached/memcached_info              | Auxiliary — Memcached version/probe                                               |
            | 205 | exploit/multi/mongodb/mongo_eval_rce                    | Exploit — MongoDB eval code execution variants                                    |
            | 206 | auxiliary/scanner/docker/docker_api                     | Auxiliary — detect exposed Docker API                                             |
            | 207 | exploit/multi/http/docker_api_rce                       | Exploit — remote code via Docker API (example)                                    |
            | 208 | auxiliary/scanner/jenkins/jenkins_version               | Auxiliary — Jenkins version probe                                                 |
            | 209 | auxiliary/scanner/jenkins/jenkins_script_console        | Auxiliary — access Jenkins script console check                                   |
            | 210 | auxiliary/scanner/jenkins/crumb_bypass                  | Auxiliary — Jenkins CSRF/crumb checks                                             |
            | 211 | exploit/multi/http/jenkins_authenticated_rce            | Exploit — authenticated Jenkins RCE variants                                      |
            | 212 | auxiliary/scanner/http/spring4shell_check               | Auxiliary — Spring4Shell detection (example)                                      |
            | 213 | exploit/multi/http/spring4shell_rce                     | Exploit — Spring4Shell (representative)                                           |
            | 214 | auxiliary/scanner/redis/redis_info                      | Auxiliary — Redis info and config probe                                           |
            | 215 | exploit/multi/redis/redis_unauth_exec                   | Exploit — Redis unauthenticated exec variants                                     |
            | 216 | auxiliary/scanner/vmware/vmware_version                 | Auxiliary — VMware service fingerprinting                                         |
            | 217 | exploit/multi/vmware/vmware_hgfs_rce                    | Exploit — VMware guest/host RCE families                                          |
            | 218 | auxiliary/scanner/ipp/ipp_info                          | Auxiliary — IPP/printer info probe                                                |
            | 219 | exploit/multi/printer/cups_rce                          | Exploit — CUPS/printer related RCEs                                               |
            | 220 | auxiliary/scanner/http/soap_scanner                     | Auxiliary — SOAP endpoint scanning                                                |
            | 221 | exploit/multi/http/soap_wsdl_rce                        | Exploit — SOAP/WSDL related RCE                                                   |
            | 222 | auxiliary/scanner/zeroconf/avahi_scan                   | Auxiliary — Avahi/mDNS discovery                                                  |
            | 223 | auxiliary/scanner/upnp/upnp_scanner                     | Auxiliary — UPnP device fingerprinting                                            |
            | 224 | exploit/multi/upnp/upnp_callshell                       | Exploit — UPnP CallShell / command exec families                                  |
            | 225 | auxiliary/scanner/bgp/bgp_info                          | Auxiliary — BGP speaker info probe (example)                                      |
            | 226 | auxiliary/scanner/cms/cms_fingerprint                   | Auxiliary — generic CMS fingerprinting driver                                     |
            | 227 | exploit/multi/http/ghostscript_pdf_rce                  | Exploit — Ghostscript/PDF processing RCEs                                         |
            | 228 | exploit/multi/http/mime_multipart_parsing_rce           | Exploit — multipart parsing RCE families                                          |
            | 229 | auxiliary/scanner/http/web_application_firewall_bypass  | Auxiliary — WAF detection/evasion checks                                          |
            | 230 | exploit/multi/http/waf_bypass_exploit_template          | Exploit — exploit template with WAF evasion                                       |
            | 231 | post/multi/gather/credentials/ssh_import_id             | Post — import SSH identities from host files                                      |
            | 232 | post/multi/gather/credentials/collect_aws_keys          | Post — search for AWS credentials/keys on host                                    |
            | 233 | post/multi/gather/credentials/collect_azure_tokens      | Post — find Azure tokens/configs (example)                                        |
            | 234 | post/multi/gather/browser_history                       | Post — extract browser history from sessions                                      |
            | 235 | post/multi/gather/crypto_keys                           | Post — search for crypto keys and secrets on host                                 |
            | 236 | post/windows/gather/clipboard_grab                      | Post — capture clipboard contents                                                 |
            | 237 | post/windows/manage/schtasks_persistence                | Post — create scheduled task for persistence                                      |
            | 238 | post/linux/manage/systemd_persistence                   | Post — install systemd unit for persistence                                       |
            | 239 | post/linux/gather/sudo_persistence                      | Post — find SUID/sudo misconfig persistence vectors                               |
            | 240 | post/multi/escalate/local_exploit_suggester             | Post — suggest local LPEs for target                                              |
            | 241 | post/windows/gather/rdp_sessions                        | Post — enumerate active RDP sessions                                              |
            | 242 | post/multi/gather/aws_enumeration                       | Post — enumerate AWS metadata/credentials on host                                 |
            | 243 | post/multi/gather/gce_enumeration                       | Post — enumerate Google Cloud credentials/metadata                                |
            | 244 | auxiliary/scanner/azure/azure_instance_metadata         | Auxiliary — probe Azure instance metadata access                                  |
            | 245 | auxiliary/scanner/gcp/gcp_metadata_scanner              | Auxiliary — probe GCP metadata access                                             |
            | 246 | auxiliary/scanner/icinga/icinga_api                     | Auxiliary — Icinga/Nagios API fingerprinting                                      |
            | 247 | exploit/multi/http/icinga_rce                           | Exploit — Icinga/Nagios RCE examples                                              |
            | 248 | auxiliary/scanner/tomcat/tomcat_mgr_deploy              | Auxiliary — check Tomcat manager deploy access                                    |
            | 249 | auxiliary/scanner/wordpress/xmlrpc_pingback             | Auxiliary — test WP xmlrpc pingback abuse                                         |
            | 250 | auxiliary/scanner/http/open_redirect                    | Auxiliary — discover open redirect endpoints                                      |
        
        + Ai-powered vulnerability exploitation tools
            - Nebula
            - DeepExploit
        
        + Buffer overflow
            - Why are programs vulnerable to buffer overflow ?
            - Types of buffer overflow
                1. Stack-based
                    - Registers - EBP, ESP, EIP, ESI, EDI
                    - Representation of stack
                        + ESP - Stack frame
                        + Buffer space
                        + EBP
                        + EIP - return address
                2. Heap-based
            - Buffer overflow simulation using C - Stack, Heap
            - Windows buffer overflow exploitation
                + Perform spiking
                + Perform fuzzing
                + Identify offset
                + Overwite EIP register
                + Identify bad character
                + Identify right modules / vulnerable modules
                + Generate shellcode
                + Gain access / root access
            - Buffer overflow detection tools
                + OllyDbg
                + Veracode
                + Flawfinder
                + Kiuwan
                + Splint
                + Valgrind
            - Defend against buffer overflow countermeasures
        
        + Return-oriented programming (ROP) attack
        
        + Heap spraying - bypassing ASLR & DEP
            - Steps
                1. Vulnerability identification
                2. Filling up the heap space
                3. Overwriting pointers to heap
                4. Malicious code execution
        
        + JIT spraying - bypassing ASLR & DEP
        + Exploit chaining
        + Create payload using Ai & metasploit
        + Domain mapping & exploitation with Bloodhound
        
        + Post AD enumeration using PowerView

            - Enumerating domains
            
                | Command                   | Description (to the point)                | Important args / notes            |
                |---------------------------|------------------------------------------:|-----------------------------------|
                | Get-NetDomain             | Return domain name and basic domain info  | -Domain, -Verbose                 |
                | Get-NetForest             | Return forest info (domain list, config)  | -Domain                           |
                | Get-NetForestDomain       | List all domains in the forest            | -Forest                           |
                | Get-NetForestTrustAccount | List trust account info for forest trusts | -Forest                           |
                | Get-NetDomainController   | Enumerate domain controllers              | -Domain, -LDAP, -Ping, -FullData  |
                | Get-NetSite               | List AD sites (domain topology)           | -Domain                           |
                | Get-NetSubnet             | List AD subnets                           | -Site, -Domain                    |

            - Enumerating domain policy
            
                | Command                                   | Description (to the point)                                | Important args / notes                                    |
                |-------------------------------------------|----------------------------------------------------------:|-----------------------------------------------------------|
                | Get-DomainPolicy                          | Retrieve domain policies (Kerberos, SystemAccess, etc.)   | -Domain, -Policy, -Verbose                                |
                | Get-NetGPO                                | Enumerate GPO objects                                     | -DisplayName, -GUID, -ADSPath, -ComputerName, -Verbose    |
                | Get-NetGPOGroup                           | List restricted groups / GPO group mappings               | -GPOName, -ComputerName                                   |
                | Find-GPOLocation                          | Find where a user/group/GPO is applied                    | -Identity, -GPO, -Recurse                                 |
                | Find-GPODelegation                        | Find GPO delegation and permissions                       | -GPOName, -Domain                                         |
                | Invoke-FileFinder                         | Search SYSVOL/GPO paths for files (GPP, scripts)          | -Path, -Pattern, -Recurse                                 |
                | Get-NetDomainController (policy-related)  | DCs often host policy; use -FullData to get SYSVOL paths  | -FullData                                                 |

            - Enumerating domain controllers

                | Command                   | Description (to the point)                            | Important args / notes            |
                |---------------------------|------------------------------------------------------:|-----------------------------------|
                | Get-NetDomainController   | Enumerate domain controllers                          | -Domain, -LDAP, -Ping, -FullData  |
                | Get-NetForestCatalog      | List Global Catalog servers                           | -Forest                           |
                | Get-NetSite               | Map DCs to AD sites                                   | -Domain                           |
                | Get-NetSubnet             | Map subnets to sites (helps locate DCs)               | -Site                             |
                | Get-NetDomain             | Shows domain-level DC info                            | -Domain                           |
                | Test-Server               | Connectivity/port tests against DCs (LDAP, Kerberos)  | -Server, -Port, -Timeout          |

            - Enumerating domain users

                | Command                                   | Description (to the point)                            | Important args / notes                                    |
                |-------------------------------------------|------------------------------------------------------:|-----------------------------------------------------------|
                | Get-NetUser                               | Enumerate users with many filters                     | -UserName, -SPN, -AdminCount, -Domain, -FullData, -LDAP   |
                | Get-UserProperty                          | Show available user properties or specific property   | -UserName, -Property                                      |
                | Invoke-UserHunter / Invoke-UserHunter2    | Hunt where user accounts are logged on across hosts   | -UserName, -Domain, -Verbose, -Noisy, -Threaded           |
                | Get-NetLoggedon                           | Find users logged on to a host                        | -ComputerName, -IncludeRemote, -NoPing                    |
                | Get-UserEvent                             | Query event logs for user logon/TGT events            | -ComputerName, -EventID, -Since                           |
                | Convert-NameToSid                         | Convert username to SID                               | -Name                                                     |
                | Convert-SidToName                         | Convert SID to name                                   | -Sid                                                      |
                | Get-ADObject                              | Query AD for specific user objects by filter          | -LDAPFilter, -SearchBase, -Properties                     |
                | Get-NetGroupMember                        | Show groups for a user (via group membership queries) | -UserName, -GroupName                                     |

            - Enumerating domain computers

                | Command                       | Description (to the point)                            | Important args / notes                                    |
                |-------------------------------|------------------------------------------------------:|-----------------------------------------------------------|
                | Get-NetComputer               | Enumerate computer objects                            | -ComputerName, -FullData, -Unconstrained, -Ping, -LDAP    |
                | Get-NetFileServer             | List file servers used by domain users                | -Domain, -Verbose                                         |
                | Get-NetLoggedon               | Find which users are logged onto computers            | -ComputerName, -IncludeRemote                             |
                | Get-NetSession                | List SMB sessions on a target host                    | -ComputerName, -Verbose                                   |
                | Get-NetProcess                | List processes and owners on remote host              | -ComputerName, -ProcessName                               |
                | Invoke-ShareFinder            | Discover shares across the domain (host-focused)      | -Domain, -ComputerName, -ShareName                        |
                | Find-LocalAdminAccess         | Check where an account has local admin on computers   | -Account, -ComputerName, -Threaded                        |
                | Invoke-EnumerateLocalAdmin    | Enumerate local admins across hosts                   | -ComputerList, -Threaded                                  |

            - Enumerating domain groups

                | Command                       | Description (to the point)                    | Important args / notes                    |
                |-------------------------------|----------------------------------------------:|-------------------------------------------|
                | Get-NetGroup                  | Enumerate domain groups                       | -GroupName, -Domain, -AdminCount, -LDAP   |
                | Get-NetGroupMember            | List members of a group                       | -GroupName, -Domain, -Recurse, -Verbose   |
                | Get-NetLocalGroup             | Enumerate local groups on remote host(s)      | -ComputerName, -Domain                    |
                | Get-NetLocalGroupMember       | List members of local group on remote host    | -ComputerName, -GroupName                 |
                | Get-NetGPOGroup               | Map GPO to groups (restricted groups)         | -GPOName, -Domain                         |
                | Get-NetUser (group-focused)   | Query users with group membership filters     | -GroupName                                |

            - Enumerating domain shares

                | Command               | Description (to the point)                        | Important args / notes                |
                |-----------------------|--------------------------------------------------:|---------------------------------------|
                | Get-NetShare          | List SMB shares on a server                       | -ComputerName, -Domain, -ShareName    |
                | Invoke-ShareFinder    | Find shares across domain hosts                   | -Domain, -ShareName, -Threaded        |
                | Find-DomainShare      | Search domain shares with optional access checks  | -Domain, -ShareName, -CheckAccess     |
                | Get-DFSshare          | Enumerate DFS shares and referrals                | -Domain, -Server                      |
                | Invoke-FileFinder     | Search files within shares / SYSVOL / Netlogon    | -Path, -Pattern, -Recurse             |
                | Get-NetSession        | Show active SMB sessions (helps infer share use)  | -ComputerName                         |

            - Enumerating group policies and OUs

                | Command               | Description (to the point)                        | Important args / notes                        |
                |-----------------------|--------------------------------------------------:|-----------------------------------------------|
                | Get-NetGPO            | Enumerate GPOs and basic GPO attributes           | -DisplayName, -GUID, -ADSPath, -ComputerName  |
                | Get-NetGPOGroup       | Enumerate GPO group / restricted groups entries   | -GPOName                                      |
                | Find-GPOLocation      | Find where a GPO, user, or group is applied       | -GPO, -User, -Group, -Recurse                 |
                | Find-GPODelegation    | Enumerate GPO delegations/permissions             | -GPOName                                      |
                | Get-NetOU             | Enumerate Organizational Units                    | -OUName, -FullData, -LDAP                     |
                | Get-ADObject          | Query OUs and objects with LDAP filter            | -SearchBase, -LDAPFilter, -Properties         |
                | Invoke-FileFinder     | Search SYSVOL/Netlogon for GPO scripts/GPP        | -Path, -Pattern                               |
                | Get-GUIDMap           | Map GPO/AD GUIDs to display names                 | -GUID                                         |

            - Enumerating ACLs

                | Command                       | Description (to the point)                            | Important args / notes                        |
                |-------------------------------|------------------------------------------------------:|-----------------------------------------------|
                | Get-ObjectAcl                 | Retrieve ACLs on an AD object                         | -DistinguishedName, -ResolveGUIDs, -Verbose   |
                | Get-DomainObjectAcl           | Retrieve ACLs across domain objects (specialized)     | -Domain, -Identity, -ResolveGUIDs             |
                | Invoke-ACLScanner             | Scan domain to find interesting/modifiable ACLs       | -Domain, -IncludeSids, -Verbose, -OutFile     |
                | Get-PathAcl                   | Get filesystem ACLs for a file path (local/remote)    | -Path, -ComputerName                          |
                | Get-NetShare (ACL-related)    | Inspect share ACLs/permissions on shares              | -ComputerName, -ShareName                     |
                | Get-ADObject                  | Pull object attributes including ntSecurityDescriptor | -LDAPFilter, -Properties ntSecurityDescriptor |
                | Get-GPO / Find-GPODelegation  | Check GPO delegation ACLs                             | -GPOName                                      |

            - Enumerating domain trust and forests

                | Command                                       | Description (to the point)                        | Important args / notes    |
                |-----------------------------------------------|--------------------------------------------------:|---------------------------|
                | Get-NetForest                                 | Return forest information (domains, schema)       | -Forest                   |
                | Get-NetForestDomain                           | List domains in the forest                        | -Forest                   |
                | Get-NetDomainTrust                            | Enumerate domain trust relationships              | -Domain, -All             |
                | Get-NetForestCatalog                          | List Global Catalog servers (cross-domain info)   | -Forest                   |
                | Get-NetDomainController                       | Enumerate DCs across trusted domains              | -Domain                   |
                | Get-NetDomainSID / Get-NetDomainSID (alias)   | Return domain SID (useful when mapping trusts)    | -Domain                   |
                | Get-NetSite / Get-NetSubnet                   | View topology across trusts/forest boundaries     | -Domain                   |

            - Identifying insecurities using ghostpack seatbelt

                | Command                                                                                       | Description (to the point)                                    |
                |-----------------------------------------------------------------------------------------------|---------------------------------------------------------------|
                | Seatbelt.exe -group=all                                                                       | Run all checks (default groups aggregated)                    |
                | Seatbelt.exe -group=system                                                                    | Run system-level checks (services, patches, firewall, LSA)    |
                | Seatbelt.exe -group=user                                                                      | Run user-level checks (browsers, creds, history)              |
                | Seatbelt.exe -group=network                                                                   | Run network-related checks (shares, network profiles, SMB)    |
                | Seatbelt.exe -group=sec                                                                       | Run security-related checks (AV, UAC, Windows Defender)       |
                | Seatbelt.exe -module=OSInfo -full                                                             | Run only OSInfo with full output                              |
                | Seatbelt.exe -module=LocalUsers -computername=HOST -username=USER -password=PASS              | Enumerate local users on remote host with creds               |
                | Seatbelt.exe -module=LocalGroups -computername=HOST                                           | Enumerate local groups on remote host                         |
                | Seatbelt.exe -module=Services -full -outputfile=services.json -format=json                    | Full service enumeration and save JSON output                 |
                | Seatbelt.exe -module=AutoRuns -full                                                           | Enumerate autoruns (registry, services, scheduled tasks)      |
                | Seatbelt.exe -module=UnquotedServicePaths -outputfile=unquoted.txt                            | Detect unquoted service path issues and export                |
                | Seatbelt.exe -module=WeakServicePermissions -computername=HOST                                | Find services with weak ACLs on HOST                          |
                | Seatbelt.exe -module=ScheduledTasks -full -computername=HOST                                  | List scheduled tasks (full) on HOST                           |
                | Seatbelt.exe -module=ProcessOwners -computername=HOST -outputfile=procs.csv -format=csv       | List processes with owners and save CSV                       |
                | Seatbelt.exe -module=LoggedOnUsers -include-local                                             | Show currently logged-on users including local sessions       |
                | Seatbelt.exe -module=LogonSessions -since=48h                                                 | Show recent logon sessions in last 48 hours                   |
                | Seatbelt.exe -module=RDPsettings -module=RDPSessions                                          | Dump RDP config and active RDP sessions                       |
                | Seatbelt.exe -module=NetworkShares -computername=HOST -checkwrite                             | Enumerate shares and test write access                        |
                | Seatbelt.exe -module=MappedDrives -userprofile=C:\Users\USER                                  | List mapped drives for specified profile                      |
                | Seatbelt.exe -module=BrowserPasswords -userprofile=C:\Users\USER -outputfile=browsers.json    | Attempt to enumerate browser-stored credentials and save      |
                | Seatbelt.exe -module=ChromiumBookmarks -userprofile=C:\Users\USER                             | Extract Chromium bookmarks from profile                       |
                | Seatbelt.exe -module=WiFiPasswords -outputfile=wifi.txt                                       | Export saved Wi-Fi profiles and keys                          |
                | Seatbelt.exe -module=CredentialManager -full                                                  | Enumerate Windows credential manager entries                  |
                | Seatbelt.exe -module=LSASettings -full                                                        | Dump LSA configuration and check risky settings               |
                | Seatbelt.exe -module=DPAPI -userprofile=C:\Users\USER -collectMasterKeys                      | Collect DPAPI masterkey artifacts for offline analysis        |
                | Seatbelt.exe -module=PowerShellEvents -since=7d -outputfile=ps_events.json                    | Export PowerShell event logs from last 7 days                 |
                | Seatbelt.exe -module=WindowsFirewall -full -computername=HOST                                 | Dump firewall rules and status on HOST                        |
                | Seatbelt.exe -module=GetBrowsers -group=chromium -outputfile=browsers.json                    | Enumerate browser artifacts for Chromium family               |
                | Seatbelt.exe -list                                                                            | Show available groups/modules and usage help                  |

2. Escalating privileges

    - Privilege escalation explained
        
        + Types - Horizontal, Vertical privilege escalation
    
    - Privilege escalation using DLL hijacking - Spartacus
        
        + Defend - Dependency walker
    
    - Privilege escalation by exploiting vulnerabilities
    
    - Privilege escalation using DyLib hijacking
        
        + Defend - DyLib hijack scanner
    
    - Privilege escalation using spectre & meltdown vulnerabilities
        
        + Defend - InSpectre, Spectre & maltdown checker
    
    - Privilege escalation using named pipe impersonation
    
    - Privilege escalation by exploiting misconfigured services
        
        + Unquoted service paths
        + Service object permissions
        
        + Unattended installs
            - Windows

                | Path                                                                              | What it commonly contains                             |
                |-----------------------------------------------------------------------------------|-------------------------------------------------------|
                | C:\unattend.xml                                                                   | Answer file placed at root (autounattend on USB)      |
                | C:\Windows\unattend.xml                                                           | Leftover answer file                                  |
                | C:\Windows\Panther\unattend.xml                                                   | Primary Windows Setup answer file location            |
                | C:\Windows\Panther\Unattend\unattend.xml                                          | Variant/subfolder copy                                |
                | C:\Windows\Panther\Unattended.xml                                                 | Variant filename (legacy/typo)                        |
                | C:\Windows\Panther\Unattend\* (any .xml/.xml.*)                                   | Setup copies/backups (unattend-original.xml, etc.)    |
                | C:\Windows\Panther\Rollback\*                                                     | Rollback copies of setup/unattend artifacts           |
                | C:\Windows\Panther\Setuperr.log, Setupact.log, C:\$Windows.~BT\Sources\Panther\*  | Setup logs referencing answer-file processing         |
                | C:\Windows\System32\Sysprep\unattend.xml                                          | Sysprep answer file inside sysprep folder             |
                | C:\Windows\System32\Sysprep\Panther\unattend.xml                                  | Sysprep/Panther area                                  |
                | C:\Windows\sysprep.inf                                                            | Legacy sysprep/answer file                            |
                | C:\sysprep.inf                                                                    | Legacy/alternate location                             |
                | X:\Windows\Panther\unattend.xml (WinPE)                                           | WinPE-mounted Winsetup during boot (X: is WinPE)      |
                | <USB root>\autounattend.xml or \unattend.xml                                      | Autounattend on installation media (USB/DVD)          |
                | %WINDIR%\Setup\Scripts\* (e.g., Wifi.xml)                                         | Setup script artifacts referenced by answer files     |
                | <mounted image>\Windows\Panther\unattend.xml                                      | Unattend files embedded in images (WIM/OS images)     |

            - Linux (common distros / installer systems)

                | Path                                                      | What it commonly contains                                                                             |
                |-----------------------------------------------------------|-------------------------------------------------------------------------------------------------------|
                | /root/anaconda-ks.cfg                                     | Kickstart file saved by Anaconda after install (RHEL/CentOS/Fedora)                                   |
                | /tmp/ks.cfg                                               | Kickstart file placed temporarily during installation                                                 |
                | /var/log/anaconda/ks.cfg                                  | Copy of kickstart used by Anaconda installer                                                          |
                | /var/log/anaconda/*                                       | Anaconda logs referencing kickstart and install actions                                               |
                | /root/ks.cfg                                              | Alternate location admins place kickstart for later use                                               |
                | /mnt/sysimage/root/anaconda-ks.cfg                        | Kickstart embedded in chrooted installs (installer target)                                            |
                | /preseed.cfg                                              | Debian preseed file on media root (live/CD installs)                                                  |
                | /cdrom/preseed.cfg                                        | Preseed file on installation media (Debian/Ubuntu)                                                    |
                | /var/log/installer/                                       | Debian/Ubuntu installer logs and used preseed snippets                                                |
                | /etc/locale.alias or /var/lib/dpkg/info/*                 | Installer-affiliated files referenced by preseeds (varies)                                            |
                | /var/lib/cloud/seed/nocloud/user-data                     | cloud-init user-data (Autoinstall / NoCloud seed)                                                     |
                | /var/lib/cloud/seed/nocloud/meta-data                     | cloud-init metadata for NoCloud (used with user-data)                                                 |
                | /var/lib/cloud/instances/*/user-data.txt                  | Cloud-init instance user-data captured after install                                                  |
                | /etc/cloud/cloud.cfg.d/*.cfg                              | cloud-init configuration snippets (autoinstall/customizations)                                        |
                | /var/log/cloud-init.log                                   | cloud-init runtime log (records autoinstall actions)                                                  |
                | /var/log/installer/syslog                                 | Autoinstall/syslog for Ubuntu server autoinstall                                                      |
                | /var/log/ubuntu-release-upgrader/                         | Upgrade/install logs with autoinstall traces                                                          |
                | /boot/grub/* or kernel cmdline (e.g., ks=, preseed/file=) | Kickstart/preseed passed via kernel cmdline (PXE/ISO boot options)                                    |
                | /srv/tftp/ or /var/lib/tftpboot/ (PXE servers)            | Common TFTP/PXE root locations where unattended configs are served (ks.cfg, preseed.cfg, user-data)   |
                | /var/www/html/ or /srv/ (HTTP server)                     | HTTP-served unattended files referenced by kernel cmdline (e.g., http://server/ks.cfg)                |
        
    - Pivoting & relaying to hack external machines
        
        + Pivoting steps
            1. Discover live hosts in the network
            2. Set up routing rules
            3. Scan ports of live systems
            4. Exploit vulnerable services
        
        + Relaying steps
            1. Set up port forwarding rules
            2. Access the system resources

    - Privilege escalation using misconfigured NFS
    
    - Privilege escalation by bypassing user account control (UAC)
        + Bypassing UAC protection
        + Bypassing UAC protection via memory injection
        + Bypassing UAC protection through FodHelper registry key
        + Bypassing UAC protection through Eventvwr registry key
        + Bypassing UAC protection through COM handler hijack
    
    - Privilege escalation by abusing boot or logon initialization scripts
        + Logon scripts (windows)
        + Logon scripts (Mac)
        + Network logon scripts
        + RC scripts
        + Startup items
    
    - Privilege escalation by modifying domain policy - Group policy modification, Domain trust modification
    
    - DCSync attack
        
        + Stages
            1. Performs external reconnaissance
            2. Compromises the targeted machine
            3. Performs internal reconnaissance
            4. Escalates local privileges
            5. Compromises credentials by sending commands to DC
            6. Performs admin-level reconnaissance
            7. Performs malicious remote code execution
            8. Gains domain admin credentials
        
        + Required access rights
            - Replicating directory changes
            - Replicating directory changes all
            - Replicating directory changes in filtered set
    
    - Living of the land (LOTL) attack explained
    - Domain escalation
    
    - Privilege escalation by abusing active directory certificate services (ADCS)
        + Working of Active Directory Request-Reponse
            - AS & TGT = Authentication server & Ticket Granting Ticket
                1. AS-REQ   = User password > Hash > Encrypt request using that hash > Send to AS
                2. AS-Auth  = Look for user hash in NTDS.dit > decrypt request using it > Check > Verified
                3. AS-RES   = Encrypt response data using krbtgt account hash {TGT} + Encrypt session key data with user's password hash > Send
                4. AS-RECV  = Hold response in LSASS memory > will sent to TGS
            - TGS = Ticket Granting Service / Ticket Granting Server
                1. TGS-REQ  = TGT sent to TGS > Verify
                2. TGS-RES  = Encrypt service ticket with specific service machine password hash > Send
                3. SRV-REQ  = Send request to specific service with TGS-RES ticket > Verify with own machine password hash > Grant Access

        + Attack Terminologies
            - Pre-Authentication off    = AS-REP Roasting
            - Service Ticket Request    = Kerberoasting
            - KRBTGT Account            = Golden Ticket Attack
            - Service Account           = Silver Ticket Attack
            - LSASS Memory              = Pass-the-Hash Attack


    - Other privilege escalation techniques
        + Access token manipulation
        + Parent PID spoofing
        + Application shimming
        + Filesystem permission weakness
        + Path interception
        + Abusing accessibility features
        + SID history injection
        + COM hijacking
        + Scheduled task in windows & linux
        + Launch daemon
        + Plist modification
        + Setuid & Setgid
        + Web shell
        + Abusing sudo rights
        + Abusing SUID and SGID permissions
        + Kernel exploits
        + Abusing '.' in the path
        + Abusing elevation control mechanism on macOS
        + Process injection via Ptrace system calls
        + Abusing microsoft software installer (MSI)
        + Abusing windows filtering platform (WFP) - noFilter attack
            - Token duplication via WfpAle component
            - Token duplication via IPsec connection
    
    - Tools
        + BeRoot
        + pwncat
        + PowerSploit
        + Traitor
        + PEASS-ng
        + FullPowers
    
    - Defend against privilege escalation
        + Defend against abuse of sudo rights
        + Defend against DCSync attacks
        + Defend against PPID spoofing
        + Defend against exploiting ADCS

3. Maintaining access

    - Executing applications - Keyloggers, Backdoors, Crackers, Spyware
        
        + Tools for executing applications
            - Dameware remote support
            - Ninja
            - Pupy
            - PDQ Deploy
            - ManageEngine endpoint central
            - PsExec
        
        + Remote code execution (RCE) techniques
            - Exploitation for client execution ( Objectives - Arbitrary code execution )
                + Web browser based exploitation
                + Office-application based exploitation
                + Third party applications based exploitation            
            - Service execution
            - Windows management instrumentation (WMI)
            - Windows remote management (WinRM)
        
        + Keyloggers
            
            - What a keyloggers can do ?
            
            - Types of keyloggers
                
                + Hardware keystroke loggers
                    1. PC/BIOS embeded
                    2. Keylogger keyboard
                    3. External keylogger
                        - PS/2 & USB keylogger
                        - Acoustic/CAM keylogger
                        - Bluetooth keylogger
                        - Wi-fi Keylogger
                
                + Software keystroke loggers
                    1. Application keylogger
                    2. Kernel/RootKit/Device driver keylogger
                    3. Hypervisor based keylogger - malware hypervisor
                    4. Form grabbing based keylogger
                    5. Javascript based keylogger
                    6. Memory injection based keylogger
            
            - Remote keylogger attack using metasploit
                + Keyscan_start, Keyscan_dump
                + post/windows/capture/lockout_keylogger
                + post/windows/capture/keylog_recorder
            
            - Hardware keyloggers
                + KeyGrabber
                + KeyGrabber Air USB
                + KeyCarbon
                + Keyboard logger
                + KeyGhost
                + KEYKatcher
            
            - Windows software keyloggers
                + Spyrix personal monitor
                + REFOG personal monitor
                + All in one keylogger
                + Revealer keylogger pro
                + NetBull
                + Spytector
            
            - MacOS software keyloggers
                + Hoverwatch
                + Spyrix keylogger for mac
                + CleverControl
                + FlexiSPY
                + KidLogger
                + Perfect keylogger for mac
            
            - How to defend against keyloggers ?
                + Hardware keylogger countermeasures
                + Anti-keyloggers / Software Anti-keyloggers
                    - Zemana AntiLogger
                    - GuardedID
                    - KeyScrambler
                    - Oxynger KeyShield
                    - Ghostpress
                    - SpyShelter
        
        + Spywares
            
            - Spyware propagation
            - What does spyware do ?
            
            - Types of spywares
                1. Desktop spyware
                    + CurrentWare
                    + FlexiSPY
                    + NetVizor
                    + SoftActivity Monitor
                    + SoftActivity TS Monitor
                2. Email spyware
                3. Internet spyware
                4. Child-Monitoring spyware
                5. Screen-Capturing spyware
                6. USB spyware
                    + USB Monitor
                    + USBDeview
                    + Advanced USB Port Monitor
                    + Free USB Analyzer
                7. Audio spyware
                    + TheOneSpy
                    + Snooper
                8. Video spyware
                    + iSpy
                    + Perfect IP Camera Viewer
                    + Optiview VMS
                    + Eyeline Video Surveillance Software
                9. Print spyware
                10. Telephone/Cellphone spyware
                    + mSpy
                    + XNSPY
                    + iKeyMonitor
                    + ONESPY
                    + Highster mobile
                11. GPS spyware
                    + SPYERA
                    + Snoopza
                    + MobiStealth
                    + FlexiSPY
                    + Mobile Tracker Free
            
            - Spyware tools
                + Spytech SpyAgent
                + Spyrix personal monitor
            
            - How to defend against spyware ?
                + Anti-spyware
                    - SUPERAntiSpyware
                    - Kaspersky Total Security 20
                    - SecureAnywhere Internet Security Complete
                    - Avast One
                    - MacScan 3
                    - Malwarebytes
        
        + Backdoors
        + Crackers
    
    - Hiding files

        + Rootkits

            - What are rootkits ?
            
            - How they works ?
                + System hooking
                + Inline function hooking
                + Direct kernel object manipulation (DKOM)
            
            - Rootkits comprises of ...
                + backdoor programs
                + DDoS programs
                + Packet sniffer
                + Log-wiping utilities
                + IRC bots and much more
            
            - Rootkits entry points
            - Objectives of rootkits
            
            - Types of rootkits
                1. Hypervisor-level rootkits
                2. Hardware/Firmware rootkits
                3. Kernel-level rootkits
                4. Boot-loader-level rootkits (bootkits)
                5. Application-level/User-mode rootkits
                6. Library-level rootkits
                7. Memory rootkits
            
            - Popular rootkits
                + FudModule Rootkit
                + Fire Chili Rootkit
                + CopperStealer
                + Syslogk
                + Stealthy Universal Rootkit
                + Reptile Rootkit
                + CosmicStrand
            
            - Detecting rootkits
                + Integrity-based
                + Signature-based
                + Heuristic/Behaviour-based
                + Runtime execution path profiling
                + Cross-view-based
                + Alternative trusted medium
                + Analyzing memory dumps
                + Virtualization-based analysis
            
            - Manual detection steps
                + Steps to detect rootkits by examining the filesystem are as follows ...
                    1. Run `dir /s /b /ah` and `dir /s b /a-h` inside the potentially infected OS and save the results.
                    2. Boot into a clean USB, run `dir /s /b /ah` and `dir /s b /a-h` on same drive, and save the obtained results.
                    3. Run the latest version of the `WinMerge` tool on the two sets of results to detect file hiding ghostware (i.e., invisible inside, but visible from the outside).

                + Steps to detect rootkits by examining the registry are as follows ...
                    1. Run `regedit.exe` from inside the potentially infected OSs.
                    2. Export `HKEY_LOCAL_MACHINE\SOFTWARE` and `HKEY_LOCAL_MACHINE\SYSTEM` hives in text file format.
                    3. Boot into a clean USB (such as WinPE).
                    4. Run `regedit.exe`.
                    5. Create a new key, such as `HKEY_LOCAL_MACHINE\Temp`.
                    6. Load the registry hives named Software and System from the suspect OS. The default location will be `c:\windows\system32\config\software` and `c:\windows\system32\config\system`.
                    7. Export these registry hives in text file format. (The registry hives are stored in binary format and Steps 6 and 7 convert the files to text.)
                    8. Launch the WinMerge tool from the USB and compare the two sets of results to detect file-hiding malware (i.e., invisible inside, but visible from the outside).
            
            - How to defend against rootkits ?
            - Anti-Rootkits
                + GMER (http://www.gmer.net)
                + Stinger (https://www.trellix.conm)
                + Avast One (https://www.avast.com)
                + TDSSKiller (https://usa.kaspersky.com)
                + Malwarebytes Anti-Rootkit (https://www.malwarebytes.com)
                + AVG Rootkit Scanner (https://www.avg.com)
        
        + NTFS data stream & ADS
            
            - How to create NTFS streams ?
                1. Launch `c:\>notepad myfile.txt:lion.txt`, click `Yes` to create the new file, enter some data, and Save the file
                2. Launch `c:\>notepad myfile.txt:tiger.txt`, click `Yes` to create the new file, enter some data, and Save the file
                3. View the file size of `myfile.txt` (It should be zero)
                
                > Note: Notepad is a stream-compliant application. You should not use alternate streams to store critical information.
            
            - NTFS stream manipulation
                1. Hide Trojan.exe inside Readme.txt as an ADS - `type C:\Trojan.exe > C:\Readme.txt:Trojan.exe`
                2. Create a link (shortcut) that points to the ADS - `mklink C:\backdoor.exe C:\Readme.txt:Trojan.exe`
                3. Execute the hidden payload via the link - `C:\>backdoor.exe`
                4. Read the ADS with Notepad (example) - `notepad C:\Readme.txt:Trojan.exe`
            
            - How to defend against NTFS streams ?
            
            - NTFS streams detectors
                + Stream armor (https://securityxploded.com)
                + Stream Detector (https://wwwnovirusthanks. org)
                + GMER (http://www.gmer.net)
                + ADS Scanner (https://www.pointstone.com)
                + Streams (https://learn.microsoft.com)
                + AlternateStreamView (https://www.nirsoft.net)
        
        + Steganography
            
            - Steganography explained
            
            - Classification of steganography
                
                + Technical steganography
                    1. Invisible ink
                        - Applications of invisible ink are as follows ...
                            + Espionage
                            + Anti-counterfeiting
                            + Property marking
                            + Hand stamping for venue readmission
                            + Identification marking in manufacturing
                    2. Microdots
                    3. Computer-based methods
                        - Substitution techniques
                        - Transform domain techniques
                        - Spread spectrum techniques
                        - Statistical techniques
                        - Distortion techniques
                        - Cover generation techniques
                
                + Linguistic steganography
                    1. Semagrams
                        - Visual semagrams
                        - Text semagrams
                    2. Open codes
                        - Jargon codes
                        - Covered ciphers
                            + Null ciphers
                            + Grille ciphers
            
            - Types of steganography based on cover medium
                
                1. Image steganography
                    + Techniques
                        - Least-significant-bit insertion
                        - Masking & Filtering
                        - Algorithms & Transformation
                            + Types of transformation in compression algorithms - Fast fourier, Discreat cosine, Wavelet transformation
                    + Tools
                        - OpenStego (https://www.openstego.com)
                        - StegOnline (https://georgeom.net)
                        - Coagula (https://www.abc.se)
                        - SSuite Picsel (https://www.ssuitesoft.com)
                        - CryptaPix (https://www.briggsoft.com)
                
                2. Document steganography
                    + Tools
                        - StegoStick (https://sourceforge.net)
                        - StegJ (https://sourceforge.net)
                        - Office XML (https://www.irongeek.com)
                        - SNOW (https://darkside.com.au)
                        - Data Stash (https://www.skyjuicesoftware.com)
                
                3. Folder steganography
                    + Tools
                        - GiliSoft File Lock Pro (https://www.gilisoft.com)
                        - Folder Lock (https://www.newsoftwore's.net)
                        - Hide Folders 5 (https://fspro.net)
                        - InvisibleSecrets (https://www.east-tec.com)
                        - QuickCrypto (http://www.quickcrypto.com)
                
                4. Video steganography
                    + Tools
                        - OmniHide Pro (https://omnihide.com)
                        - RT Steganography (https://sourceforge net)
                        - StegoStick (https://sourceforge.net)
                        - OpenPuff (https://embeddedsw.net)
                        - MSU StegoVideo (http://www.compression.ru)
                
                5. Audio steganography
                    + Techniques / Methods
                        - Echo data hiding
                        - Spread spectrum method
                            + Direct-sequence - DSSS
                            + Frequency-hopping - FHSS
                        - LSB coding
                        - Tone insertion
                        - Phase encoding
                    + Tools
                        - DeepSound (https//ipinsoft.net)
                        - BitCrypt (http://bitcrypt.moshe-szweizer.com)
                        - StegoStick (https://sourceforge.net)
                        - MP3Stego (https://www.petitcolas.net)
                        - QuickCrypto (http://www.quickcrypto.com)
                        - spectrology (https://github.com)
                
                6. White space steganography
                    + Tools
                        - Snow - https://darkside.com.au
                
                8. Spam/Email steganography
                    + Tools
                        - Spam Mimic - https://www.spammimic.com
                
                8. Others types
                    + Natural text steganography
                    + Hidden OS steganography
                    + C++ source-code steganography
                    + Compressed data steganography
                    + Web steganography
            
            - Steganalysis
                
                + Challenges of steganalysis

                + steganography terms
                    - Cover-medium      : The original, unmodified carrier (image, audio, video, text) chosen to hide data
                    - Stego-medium      : The carrier after data has been embedded (i.e., the modified medium that carries the secret)
                    - Stego-object      : The file or object instance that contains hidden data — essentially the stego-medium as a discrete object (e.g., stego.png)
                    - Stego-cover       : The specific cover-medium that has been turned into a stego-object (cover → stego-cover after embedding); term often used interchangeably with stego-medium/stego-object.
                    - Stego-algorithms  : The embedding and extraction methods used to hide/recover data (examples: LSB, DCT-based, spread-spectrum, transform-domain, adaptive schemes).

                    > Notes : cover-medium = the innocent original
                    >         stego-medium/stego-object/stego-cover refer to the modified carrier containing the secret
                    >         stego-algorithms are the methods that perform the conversion
                
                + Methods / Attacks on steganography
                    
                    | Method                        | Description                                                                                                                                   |
                    |-------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------|
                    | Stego-only                    | Only the stego object is available for analysis                                                                                               |
                    | Known-stego                   | The attacker has access to the stego algorithm and both the cover medium and the stego-object                                                 |
                    | Known-message                 | The attacker has access to the hidden message and the stego object                                                                            |
                    | Known-cover                   | The attacker compares the stego-object and the cover medium to identify the hidden message                                                    |
                    | Chosen-message                | The attack generates stego objects from a known message using specific steganography tools in order to identify the steganography algorithms  |
                    | Chosen-stego                  | The attacker has access to the stego-object and the stego algorithm                                                                           |
                    | Chi-square                    | The attacker performs probability analysis to test whether the stego object and original data are the same or not                             |
                    | Distinguishing Statistical    | The attacker analyzes the embedding algorithm to detect distinguishing statistical changes along with the length of the embedded data         |
                    | Blind Classifier              | A blind detector is fed original or unmodified data to learn the resemblance of original data from multiple possibilities                     |
                
                + Detecting steganography based on file types - Text, Image, Audio, Video
            
            - Steganography detection tools
                + zsteg (https://github.com)
                + StegoVeritas (https://github.com)
                + Stegextract (https://github.com)
                + StegoHunt™ MP (https://www.wetstonetech.com)
                + Steganography Studio (https://stegstudio.sourceforge.net)
                + Virtual Steganographic Laboratory (VSL) (https://vsl.sourceforge.net)
    
    - Maintaining persistence
        
        + Maintaining persistence using windows sticky keys
        + Maintaining persistence by abusing boot or logon autostart execution
            - Methods
                1. Executing logon autostart - Registry run keys
                    + Enumerating assign permissions using WinPEAS
                2. Executing logon autostart - Startup folder
                    + Abusing startup folder using `icacls` - `icacls "C:\ProgramData\Microsoft\Windows\StartMenu\Programs\Startup"`
                    + Using accesschk.exe (part of Sysinternals) for identifying permissions - `accesschk.exe /accepteula "C:\ ProgramData\Microsoft\Windows\StartMenu\Programs\startup"`
        + Maintaining domain dominance through different paths
            - Techniques
                1. Remote code execution
                2. Abusing the Data Protection API (DPAPI)
                3. Malicious replication
                4. Skeleton key attack
                5. Golden ticket attack
                6. Silver ticket attack

        + Maintaining domain persistence through AdminSDHolder
        + Maintaining persistence through WMI Event Subscription
            - Important directories
                + WMI Repository File - `C:\Windows\System32\wbem\Repository\OBJECTS.DAT`
                + WMI Activity Logs / Event Log - `Microsoft-Windows-WMI-Activity/Operational`
                + Sysmon Logs / Event Log - `Microsoft-Windows-Sysmon/Operational`
            - Techniques
                1. Using command prompt - `wmic`
                2. Using WMI-Persistence Module
                3. Using PowerLurk - GitHub
        

        + Linux Post-Exploitation

            - Information-Gathering Commands
                | Command                                           | Description                                                             |
                | :-------------------------------------------------| :---------------------------------------------------------------------- |
                | `ps -ef`                                          | Displays the current process along with its process ID (PID)            |
                | `mount`                                           | Attaches a file system to the directory tree structure                  |
                | `route -n`                                        | Displays host/network names in numeric form                             |
                | `/sbin/ifconfig -a`                               | Displays network configuration details                                  |
                | `cat /etc/crontab`                                | Displays running cron jobs                                              |
                | `ls -la /etc/cron.d`                              | Displays the software package used for the specified cron job           |
                | `cat /etc/exports`                                | Displays directories that can be exported to NFS clients                |
                | `cat /etc/redhat* /etc/debian* /etc/*release`     | Displays the OS version details                                         |
                | `ls /etc/rc*`                                     | Lists bootup services                                                   |
                | `egrep -e '/bin/(ba)?sh' /etc/passwd`             | Displays all the users who have shell access                            |
                | `cat ~/.ssh/`                                     | Displays SSH relationships and login details                            |

            - File-System Commands
                | Command                                                                                   | Description                                           |
                | :-----------------------------------------------------------------------------------------| :-----------------------------------------------------|
                | `find / -perm -3000 -ls 2> /dev/null`                                                     | Discovers SUID-executable binaries                    |
                | `find / -path /sys -prune -o -path /proc -prune -o -type f -perm -o=w -ls 2> /dev/null`   | Discovers world-writable files                        |
                | `chmod o-w file`                                                                          | Disables write access to a file                       |
                | `find / -path /sys -prune -o -path /proc -prune -o -type d -perm -o=w -ls 2> /dev/null`   | Discovers world-writable directories                  |
                | `find / -name "*.txt" -ls 2> /dev/null`                                                   | Discovers .txt files on the system                    |
                | `sudo -l`                                                                                 | Displays the list of permitted and forbidden commands |
                | `openssl s_client -connect <hostname>:<port> -showcerts`                                  | Displays all certificates' details                    |
                | `keytool -list -v -keystore keystore.jks`                                                 | Displays contents of keystore files and alias names   |

        + Windows Post-Exploitation
            
            - File-System Commands
                | Command                       | Description                                             |
                | :-----------------------------| :-------------------------------------------------------|
                | `dir /a:h`                    | Retrieves the directory names with hidden attributes    |
                | `findstr /E ".txt" > txt.txt` | Retrieves all the text files                            |
                | `findstr /E ".log" > log.txt` | Retrieves all the log files                             |
                | `findstr /E ".doc" > doc.txt` | Retrieves all the document files                        |
            
            - Hash Computing Commands
                | Command                             | Description                        |
                | :---------------------------------- | :--------------------------------- |
                | `Get-FileHash <file-name> -a md5`   | Generates MD5 hashes               |
                | `Get-FileHash <file-name> -a sha1`  | Generates SHA-1 hashes             |
                | `Get-FileHash <file-name>`          | Retrieves SHA-256 hashes by default|

            - Registry Commands
                | Command                                                                                                                   | Description                                                                                                                                               |
                | :------------------------------------------------------------------------------------------------------------------------ | :-------------------------------------------------------------------------------------------------------------------------------------------------------- |
                | `reg query HKEY_LOCAL_MACHINE/f credential /t REG_SZ /s > hklm_password.txt`                                              | Detects the registry hives for the value “credential”                                                                                                     |
                | `reg query HKEY_LOCAL_MACHINE\SOFTWARE\Policies\Microsoft\Windows\Installer /v AlwaysInstallElevated > reg_always.txt`    | Checks whether any package is installed with elevated privileges. If value is "1", the installer uses elevated privileges for installing applications.    |
                | `reg query HKEY_LOCAL_MACHINE\Software\Microsoft\Windows\CurrentVersion\Uninstall >> ListofInstalledPrograms.txt`         | Provides a list of all programs to query a registry                                                                                                       |

            - Scheduler Commands
                | Command                                       | Description                                   |
                | :-------------------------------------------- | :-------------------------------------------- |
                | `schtasks /query /fo LIST /v > schtasks.txt`  | Retrieves the scheduled task list             |
                | `tasklist /SVC > tasklist.txt`                | Retrieves all currently active processes      |

            - WMIC Commands
                | Command                                                                   | Description                                                 |
                | :------------------------------------------------------------------------ | :---------------------------------------------------------- |
                | `wmic os where Primary='TRUE' reboot`                                     | Reboots Windows                                             |
                | `wmic service get name,displayname,pathname,startmode > wmic_service.txt` | Retrieves the service name, path of the executable, etc.    |
                | `wmic /node:"" product get name,version,vendor`                           | Displays the details of the installed software              |
                | `wmic cpu get`                                                            | Retrieves the processor's details                           |
                | `wmic useraccount get name,sid`                                           | Retrieves login names and their SIDs                        |

            - Net Commands
                | Command                               | Description                                                       |
                | :------------------------------------ | :---------------------------------------------------------------- |
                | `net config rdr`                      | Shows domain connection details                                   |
                | `net computer \\computername /add`    | Adds a computer to the domain                                     |
                | `net view`                            | Displays the list of computers and networks devices in the domain |
                | `net view \\host`                     | Displays the name of the host computer                            |
                | `net share`                           | Helps manage shared resources with the appropriate parameters     |

            - Network Commands
                | Command                           | Description                                            |
                | :-------------------------------- | :----------------------------------------------------- |
                | `route print` or `netstat -r`     | Displays routing tables for the destination            |
                | `arp -a`                          | Shows the ARP table for a specific IP address          |
                | `ipconfig /all`                   | Displays IP configuration details                      |
                | `getmac`                          | Retrieves the physical address                         |

            - Service Commands
                | Command                                                                           | Description                                            |
                | :-------------------------------------------------------------------------------- | :----------------------------------------------------- |
                | `sc queryex type=service state=all`                                               | Lists all the available services                       |
                | `sc queryex type=service state=all \| find /i "Name of the service: myService"`   | Lists details about the specified service              |
                | `net start or stop`                                                               | Starts/stops a network service                         |
                | `netsh firewall show state`                                                       | Displays the current firewall state                    |
                | `netsh firewall show config`                                                      | Displays firewall settings                             |
                | `netsh advfirewall set currentprofile state off`                                  | Turns off the firewall service for the current profile |
                | `netsh advfirewall set allprofiles state off`                                     | Turns off the firewall service for all profiles        |

            - Remote Execution Commands
                | Command                                                                                                           | Description                                                                       |
                | :---------------------------------------------------------------------------------------------------------------- | :-------------------------------------------------------------------------------- |
                | `wmic /node:<IP address> /user:administrator /password:$PASSWORD bios get serialnumber`                           | Retrieves the PC's serial number                                                  |
                | `taskkill.exe /S <IP address> /U domain\username /FI "eset"`                                                      | Terminates services associated with eset                                          |
                | `tasklist.exe /S <IP address> /U domain\username`                                                                 | Defines the user context to execute commands                                      |
                | `tasklist.exe /S <IP address> /U domain\username /FI "USERNAME eq NT AUTHORITY\SYSTEM" /FI "STATUS eq running"`   | Retrieves all the processes running on the system that are not actually "SYSTEM"  |

            - Sysinternals Commands
                | Command                                     | Description                                                    |
                | :------------------------------------------ | :------------------------------------------------------------- |
                | `psexec -i \\<RemoteSystem> cmd`            | Establishes an interactive CMD with a remote system            |
                | `psexec -i \\<RemoteSystem> -c file.exe`    | Copies file.txt from the local machine to a remote computer    |
                | `psexec -i -d -s c:\windows\regedit.exe`    | Retrieves the contents of security keys and SAM                |
                | `psexec -i \\<RemoteSystem> ipconfig /all`  | Displays a remote system's network information                 |

            - Authenticated WMI Exec via PowerShell
                | Commands                                                    | Description                             |
                | :---------------------------------------------------------- | :-------------------------------------- |
                | `msf > use exploit/windows/local/ps_wmi_exec`               | Launches a suitable local exploit       |
                | `msf exploit(windows/local/ps_wmi_exec) > show targets`     | Displays the list of targets            |
                | `msf exploit(windows/local/ps_wmi_exec) > show options`     | Displays all the available options      |
                | `msf exploit(windows/local/ps_wmi_exec) > show payloads`    | Displays possible payloads              |
                | `msf exploit(windows/local/ps_wmi_exec) > show evasion`     | Displays suitable evasion options       |
        
        + How to defend against persistence attacks ?


4. Clearing Logs

    - Covering tracks
        + Helpers
            - SECEVENT.EVT (security)   : Failed logins, accessing files without privileges
            - SYSEVENT.EVT (system)     : Driver failure, things not operating correctly
            - APPEVENT.EVT (applications)
        + Techniques
            - Disabling Auditing
                + Auditpol
                    - Enable    : `C:\>auditpol /set /category:"system","account logon" /success:enable /failure:enable`
                    - Disable   : `C:\>auditpol /set /category:"system","account logon" /success:disable /failure:disable`
                    - Current   : `auditpol /get /category:*`
            - Clearing Logs
                + Tools & Utilities
                    - Clear_Event_Viewer_Logs.bat - https://www.tenforums.com
                    - `clearev` meterpreter command
                    - `Clear-EventLog` powershell command
                    - `wevtutil` utility
                + Manually clearing event logs
                    - Windows   : `Start > Control Ranel > System and Security > Windows Tools > Event Viewer`
                    - Linux     : `/var/log`
            - Clearing Online Tracks
                + Use private browsing
                + Clear data in the password manager
                + Delete history in the address field
                + Delete saved sessions
                + Disable stored history
                + Delete user JavaScript
                + Delete private data
                + Set up multiple users
                + Clear cookies on exit
                + Remove Most Recently Used (MRU)
                + Clear cache on exit
                + Clear toolbar data from browsers
                + Delete downloads
                + Turn off AutoComplete
                + Disable password manager
                + Via privacy settings
                    - Start > Settings > Personalization > Start from the left pane > turn off both "Show most used apps" and "Show recently opened items in Start, Jump Lists, and File Explorer"
                + Via windows registry
                    - HKEY_LOCAL_MACHINE\sOFTWARE\Microsoft\Windows\CurrentVersion\Explorer > remove the key `RecentDocs` & delete all the values except "(Default)'

            - Covering BASH Shell Tracks
                + Disabling history : `export HISTSIZE=0`
                + Clearing history  : `history -c / -w`
                + Clearing user's complete history  : `cat /dev/null > ~/.bash_history && history -c && exit`
                + Shredding history : `shred ~/.bash_history` , `shred ~/.bash_history && cat /dev/null > ~/.bash_history && history -c && exit`

            - Manipulating Logs
            - Covering Tracks on the Network
                + Using reverse HTTP shells
                + Using reverse ICMP tunnels
                + Using DNS tunneling
                + Using TCP parameters
                    - IP identification field
                    - TCP acknowledgement number
                    - TCP initial sequence number
                
            - Covering Tracks on the Os
                + File-systems
                    | File system           	        | Used in (typical)                     | OS Support (high level)                              	| Uniqueness (what it’s “known for”)            | Notable Features                                          	        | Security Features (examples)                                  	                                | Legacy / Modern / Advanced / Future   |
                    |---------------------------------- |-------------------------------------- |------------------------------------------------------ |---------------------------------------------- |---------------------------------------------------------------------- |-------------------------------------------------------------------------------------------------- |-------------------------------------- |
                    | **FAT12**             	        | Very old floppies/embedded            | Broad, basic                                        	| Minimal/simple design                         | Simple FAT table                                      	            | Weak/none (no permissions)                                   	                                    | **Legacy**                            |
                    | **FAT16**             	        | Older removable media, DOS-era        | Broad                                                	| Still “FAT-family” simplicity                 | Simple; older constraints                              	            | Weak/none                                                 	                                    | **Legacy**                            |
                    | **FAT32**             	        | USB sticks, SD cards (common)         | Very broad                                          	| Huge compatibility                            | Widely readable/writable; ubiquitous                   	            | Weak/none                                                 	                                    | **Legacy (still common)**             |
                    | **exFAT**             	        | Modern USB/SD, removable media        | Broad (varies by OS version)                        	| Better for flash than FAT32                   | Handles large files; fewer FAT limits                 	            | Weak/none at FS layer (may rely on device/OS protection)       	                                | **Modern (portable)**                 |
                    | **NTFS**              	        | Windows internal/external drives      | Windows (native); others via drivers               	| Windows primary FS                            | Journaling, ACLs, quotas, compression                  	            | **ACLs**, EFS (older), support for disk encryption via OS (e.g., BitLocker)                       | **Modern**                            |
                    | **ReFS**              	        | Windows Server / resilient storage    | Windows Server (native)                             	| “Resilience-first” sibling to NTFS            | Integrity-focused (checks), scalability               	            | Encryption is typically via OS/storage stack; permissions model differs from NTFS                 | **Modern (server)**                   |
                    | **HFS+**              	        | Older macOS                           | macOS native; limited elsewhere                    	| Apple legacy disk layout                      | Journaling (optional), long-standing on Macs          	            | Standard macOS permissions model; disk encryption typically via macOS stack                       | **Legacy**                            |
                    | **APFS**              	        | Modern Apple internal SSDs + iOS      | Apple OSes native; limited elsewhere              	| Copy-on-write, snapshot-friendly              | Snapshots, cloning, space sharing, strong integrity  	                | Per-file encryption (device key model), secure erase behaviors                                    | **Modern**                            |
                    | **ext2**              	        | Older Linux                           | Linux                                               	| Simple ext design                             | No journaling                                          	            | UNIX perms; no native strong encryption                     	                                    | **Legacy**                            |
                    | **ext3**              	        | Older Linux with journaling           | Linux                                               	| Journaling added                              | Journaling; mature                                      	            | UNIX perms; no native strong encryption                     	                                    | **Legacy**                            |
                    | **ext4**              	        | Most mainstream Linux disks           | Linux                                               	| Performance + journaling evolution            | Journaling, extents, large files                        	            | UNIX perms; **fscrypt** support (encryption at FS level) in many setups                           | **Modern**                            |
                    | **XFS**               	        | Enterprise Linux                      | Linux                                               	| Scales extremely well                         | High throughput; very robust journaling               	            | UNIX perms; encryption usually via layers (LUKS) or FS-layer features depending on distro/kernels | **Modern (enterprise)**               |
                    | **Btrfs**             	        | Feature-rich Linux storage            | Linux                                               	| Copy-on-write + rich features                 | Snapshots, subvolumes, checksums, send/receive, RAID-like concepts    | UNIX perms; encryption via **fscrypt** and/or other approaches depending on setup                 | **Advanced**                          |
                    | **ZFS** *(OpenZFS)*  	            | Storage appliances, servers           | Native: Linux/BSD via OpenZFS; not default everywhere | End-to-end checksums + snapshots/replication  | Snapshots, clones, compression, RAID-like concepts    	            | ZFS dataset encryption (in supported versions/configs)    	                                    | **Advanced**                          |
                    | **f2fs**              	        | Flash-friendly Linux (phones/SSDs)    | Linux                                               	| Designed for flash                            | Log-structured; good write behavior on flash           	            | UNIX perms; encryption often via LUKS or FS encryption support depending on kernel/tools          | **Advanced (flash-optimized)**        |
                    | **JFFS2**             	        | Raw flash on embedded devices         | Embedded Linux                                     	| Wear/flash aware                              | Good for small NOR flash                                 	            | Limited at FS layer; encryption usually via other layers                                          | **Legacy/Embedded**                   |
                    | **YAFFS2**            	        | NAND flash embedded                   | Embedded Linux                                     	| Successor in many embedded designs            | Designed for NAND characteristics                          	        | Limited at FS layer                                    	                                        | **Legacy/Embedded**                   |
                    | **UBIFS**             	        | NAND flash embedded (UBI volumes)     | Embedded Linux                                     	| Works with UBI                                | Good for NAND + dynamic volumes                           	        | Limited at FS layer; encryption usually elsewhere         	                                    | **Modern/Embedded**                   |
                    | **JFFS2/YAFFS2/UBIFS**            | Embedded flash systems                | Embedded Linux                                        | Flash-native tradeoffs                        | Mount-time overhead vs space efficiency varies                        | Usually depends on full system security stack                                                     | **Embedded (niche modern)**           |
                    | **SquashFS**          	        | Read-only firmware/images             | Linux                                               	| Compressed read-only FS                       | Very space-efficient images                              	            | Security mostly via signatures/access controls (not rich FS crypto)                               | **Legacy/Modern (packaging)**         |
                    | **CRAMFS**           	            | Older embedded read-only              | Linux                                               	| Very small footprint                          | Compressed RO FS                                        	            | Mostly none at FS layer                                  	                                        | **Legacy**                            |
                    | **EROFS**             	        | Read-only rootfs/images               | Linux                                               	| Read-only oriented with modern improvements   | Fast access + efficient layout                           	            | Security via signatures/verified boot more than FS crypto                                         | **Modern (read-only images)**         |
                    | **ISO 9660**          	        | CDs/DVDs read-only media              | Many OSes                                           	| Optical media standard                        | Standard directory/file layout                         	            | No native permissions/security                              	                                    | **Legacy (media)**                    |
                    | **UDF**              	            | DVDs/BDs, optical media               | Many OSes                                           	| General optical standard                      | Supports disc recording formats                         	            | No native permissions/security                              	                                    | **Legacy (media)**                    |
                    | **exFAT-in-embedded**             | SD/USB in devices                     | Device-dependent                                      | Portable flash-friendly choice                | Large-file support                                                    | Usually none at FS layer                                                                          | **Modern (embedded/portable)**        |
                    | **FAT/exFAT variants (multi-os)** | Cross-device compatibility            | Broad                                                 | “Interoperability” is the goal                | Works everywhere                                                      | Minimal inherent security                                                                         | **Portable/legacy**                   |
                    | **NFS (network FS)** 	            | Linux/enterprise shared storage       | Many OSes                                           	| Network file access                           | File sharing over NFS protocol                         	            | Security via Kerberos, TLS, firewalling (protocol-level)                                          | **Modern (network)**                  |
                    | **SMB/CIFS**          	        | Windows + mixed environments          | Windows/Linux/macOS                                	| Primary file sharing in enterprises           | Authentication, shares                                   	            | Signing/encryption depends on config; uses OS security                                            | **Modern (network)**                  |
                    | **CephFS**            	        | Distributed storage                   | Linux + clients                                     	| Distributed POSIX-like FS                     | Scales across clusters                                 	            | Auth + encryption options at cluster/network level     	                                        | **Advanced (distributed)**            |
                    | **GlusterFS**                     | Distributed file serving              | Linux typically                                     	| Scale-out file sharing                        | Replication/striping-like features                    	            | Security via TLS/auth (varies by deployment)             	                                        | **Advanced (distributed)**            |
                    | **Google Colossus / object FS**   | Large-scale storage platforms         | Platform-specific                                     | Object/different semantics                    | Often not “traditional disk FS”                                       | Security at service layer                                                                         | **Future-ish / platform-specific**    |
                    | **Future: NVMe-oF + “server-centric” integrity FS stacks** | Storage architectures | Depends | Moves integrity/security toward storage fabric | Likely more encryption/integrity automation | Stronger end-to-end integrity + fabric encryption | **Future trend** |
                    | **Future: stronger FS-layer encryption + verified snapshots** | Consumer + enterprise | Kernel/OS dependent | More default-secure storage | Snapshot/clone with cryptographic integrity | Expect wider default encryption + verifiable boot integration | **Future trend** |

                + Windows
                    - Hide files using ADS feature
                    - Modifying time
                + UNIX/LINUX
                    - Add `.`
                    - Modifying date and time
            - Deleting Files 
                + Deleting files using `Cipher.exe`
                + Deleting windows activity history
                + Deleting incognito history
            - Disabling Windows Functionality
                + Disable last access timestamp - `fsutil`
                + Disable windows hibernation - `regedit.msc`,`powercfg.msc`,`Hiberfil.sys`
                + Disable windows virtual memory {paging file}
                + Disable system restore points
                + Disable windows thumbnail cache - `gpedit.msc`
                + Disable windows prefetch feature - `services.msc` > `SysMain (Superfetch)`

            - Hiding Artifacts
                + Hiding artifacts in windows
                    - Hiding files and folders
                    - Hiding users
                    - Hiding users accounts
                + Hiding artifacts in linux
                    - Hiding files and folders
                + Hiding artifacts in macos
                    - Hiding files and folders

    - Anti-forensics for covering tracks
        + Techniques
            - Data/File deletion
            - Password protection
            - Stegnography
            - Data hiding in file system structure
            - Minimizing footprint
            - Trail obfuscation - Timestomp, Transmogrify
                + Log cleaners
                + Zombie accounts
                + Spoofing
                + Trojan commands
                + Misinformation
            - Artifact wiping
                + BCWipe, Total WipeOut, DriveScrubber, Disk Wipe, KillDisk, R-Wipe & Clean, BitRaser File Eraser, Blancco File Eraser
            - Overwriting data/metadata
            - Program packers
                + Upx, PECompact, BurnEye, Exe Stealth Packer, and Smart Packer Pro
            - Access anonymization
    
    - Track covering tools
        + CCleaner (https://www.ccleaner.com)
        + DBAN (https://dban.org)
        + Privacy Eraser Free (https://www,eybertronsoft.com)
        + Wipe (https://privacyroot.com)
        + BleachBit (https://www.bleachbit.org)
        + east-tec Eraser (https://www.east-tec.com)
    
    - Defending against covering tracks