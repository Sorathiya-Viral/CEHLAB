# Hacking Web Servers

1. Web server concepts

    - Web server operations
    - Components of web servers
        + Document root
        + Server root - conf, logs, cgi-bin
        + Virtual document tree
        + Virtual hosting
            - Name based
            - IP-based
            - Port-based
        + Web proxy
    - Web server security issues
        + Levels of organizational security - security, network, operating system, database, web server, third party components, custom web applications
        + Common goals behind web server hacking
        + Dangerous security flaws affecting web server security
        + Impact of web server attacks
            - Compromise of user accounts
            - Website defacement
            - Secondary attacks from website
            - Root access to other applications or server
            - Data tempering
            - Data theft
            - Damage reputation of the company
        + Why are web servers compromised ?
            - Webmaster's perspective
            - Network administrator perspective
            - End user's perspective
    - Apache web server architecture
        + HTTP client
        + HTTP server / Core
            - mod_auth
            - mod_ssl
            - mod_rewrite
            - mod_proxy
        + BMMTM extensible agent
        + Application server
    - Apache vulnerabilities
        | Vulnerability | Description |
        |---|---|
        | HTTP response splitting | This vulnerability occurs when improperly validated input allows attackers to **inject malicious headers into HTTP responses**, leading to cross-site scripting (XSS), cache poisoning, or sensitive information disclosure |
        | HTTP/2 DoS by memory exhaustion on endless continuation frames | This vulnerability occurs when attackers send continuous HTTP/2 headers, leading to excessive memory consumption and a potential denial of service (DoS). Attackers take advantage of this by exhausting the server's memory, which results in the server becoming unresponsive or crash |
        | mod_macro buffer over-read | This vulnerability occurs when the **mod_macro module** improperly handles **macro expansion**, causing **buffer over-reads** that attackers exploit with crafted requests to access sensitive adjacent memory |
        | DoS in HTTP/2 with initial window size 0 | This vulnerability arises when an attacker sets the HTTP/2 initial window size to 0, **blocking data transmission** and causing a denial of service (DoS) |
        | HTTP/2 stream memory not reclaimed right away on RST | This vulnerability occurs when HTTP/2 stream memory is not freed on reset, allowing attackers to cause memory exhaustion and denial of service (DoS) |
        | Insecure default configuration | This vulnerability arises from insecure default admin credentials, leading to remote code execution (RCE) when attackers use these credentials to gain admin access |
        | Improper authorization | This vulnerability arises from improper authorization within the Submarine server's core components, allowing attackers to exploit faulty checks for unauthorized access or privilege escalation |
        | DNS rebinding in import functionality | This vulnerability allows attackers to manipulate DNS responses and access internal services due to inadequate input validation in Apache Allura |
        | Path traversal | Improper directory path limitations in Apache OFBiz allows attackers to access files outside the intended directory and potentially execute code or access sensitive data |
        | SQL injection | This vulnerability caused by improper neutralization of special elements in Apache Submarine Server Core, which allows attackers to execute arbitrary SQL queries, leading to unauthorized access and data manipulation |
    - ISS web server architecture
        + Components
            - Protocol listeners - HTTP.sys
            - WWW service
            - Windows process activation service - WAS
        + How ISS server components functions {inetinfo.exe}
    - ISS vulnerabilities
        | Vulnerability | Description |
        |---|---|
        | Trust boundary violation vulnerability | Inadequate privilege separation in Telerik Report Server allows an unauthenticated entity to access restricted functionalities |
        | Authentication bypass vulnerability | An issue in the authentication process can allow attackers to circumvent authentication and execute arbitrary code on the server |
        | CRLF cross-site scripting vulnerability | Misconfigurations in the SiteMinder Web Agent for IIS allow attackers to execute arbitrary JavaScript in a client's browser |
        | CCURE passwords exposed to administrators | Arises due to improper handling and logging of sensitive information within the IIS Server while hosting the C•CURE 9000 Web Server |
        | Arbitrary file path access vulnerability | Aquaforest TIFF Server's default configuration allows attackers to access, enumerate, or traverse directories and files, potentially bypassing authentication |
        | Windows IIS server elevation of privilege vulnerability | Improper handling of user requests in Windows IIS server allows attackers to gain unauthorized access and control the system |
        | File and directory permissions vulnerability | Incorrect default permissions in Hitachi JP1/Performance Management allows attackers to access files and directories unauthorizedly |
        | TYPO3 cross-site scripting (XSS) vulnerability | Unfiltered use of the server environment variable `PATH_INFO` in the `GeneralUtility::getIndpEnv()` can allow a remote attacker to inject malicious HTML code into web pages |
        | MailEnable vulnerability | Improper handling of file paths allows authenticated email users to add files with unsanitized content in public folders where the IIS user has permission to access |
        | XSS in password manager | Improper neutralization of user-controllable input within the /iissapi/PasswordManager.dll can allow an unauthenticated entity to inject malicious scripts and steal sensitive information |
    - Nginx web server architecture
        + Master process
        + Worker process
        + Proxy cache
            - Cache loader
            - Cache manager
        + Web server
        + Application server
        + Memcache
    - Nginx vulnerabilities
        | Vulnerability                                     | Description                                                                                                                                                                                                                                                            |
        | :------------------------------------------------ | :--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
        | NULL pointer dereference in HTTP/3                | This vulnerability occurs due to a NULL pointer dereference in Nginx's QUIC module, allowing attackers to launch DoS or remote code execution                                                                                                                              |
        | Server-side request forgery (SSRF) vulnerability  | This vulnerability in **mintplex-labs/anything-llm** allows attackers to perform internal port scanning, access non-public web apps, and delete files                                                                                                                    |
        | Remote code execution vulnerability               | This vulnerability arises from **exposed configuration settings** in Nginx-UI, allowing attackers to perform remote code execution, privilege escalation, or information disclosure                                                                                |
        | Improper certificate validation                   | This vulnerability occurs due to **improper input validation** in **Nginx-UI's Import Certificate feature**, allowing attackers to perform arbitrary file writes                                                                                                         |
        | SQL injection vulnerability                       | This vulnerability arises from **improper neutralization of SQL elements**, allowing attackers to execute arbitrary SQL queries for unauthorized access or data breaches                                                                                            |
        | Unauthenticated private keys access               | This vulnerability occurs because Nginx **does not support .htaccess files**, allowing attackers to read private keys                                                                                                                                               |
        | Excessive memory usage and CPU exhaustion in HTTP/2 | This vulnerability arises from **improper memory handling** and **excessive CPU usage** in HTTP/2 requests, allowing attackers to disrupt operations by flooding the server                                                                                              |
        | OS command injection in nginxWebUI                | This vulnerability is caused by **improper handling of file arguments** in the upload feature, allowing attackers to inject and execute OS commands remotely                                                                                                              |
        | Default file permissions vulnerability            | This vulnerability occurs because the Nginx Management Suite sets default file permissions allowing attackers to **modify sensitive files**                                                                                                                             | 