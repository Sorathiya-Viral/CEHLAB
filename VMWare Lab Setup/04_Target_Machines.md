# Windows 10/11 Enterprice Configuration

1. Setup machine with following settings...

  + Machine name          = WINDOWS10/11
  + Username              = Admin
  + Password              = Pa$$w0rd
  + IP address            = 10.10.4.64
  + Subnet mask           = 255.255.255.0
  + Default gateway       = 10.10.4.2
  + Preferred DNS server  = 10.10.4.2, 1.1.1.1

2. Create following user...

  | Username | Password | Role          |
  |:---------|:---------|:--------------|
  | Martin   | apple    | Standard      |
  | Jason    | qwerty   | Administrator |
  | Sheila   | test     | Standard      |

3. Additional things to remember after installation ...
  
  - Ensure that the Windows Defender Firewall is Off
  - Ensure that the password complexity is not set
  - Create and share folder named `CEH-Tools` that contains all tools from official lab

    + Access  = Everyone
    + Name    = CEH-Tools
    + Path    = `\\WINDOWSENT\CEH-Tools`

4. Required tools & software

  - Wireshark
  - Namp
  - Powershell 7.5.4
  - Python



# Windows Server 2022 Standard Edition

1. Setup machine with following settings...

  + Machine name          = SERVER2022
  + Username              = CEH\Administrator
  + Password              = Pa$$w0rd
  + Domain name           = CEH.com
  + IP address            = 10.10.4.22
  + Subnet mask           = 255.255.255.0
  + Default gateway       = 10.10.4.2
  + Preferred DNS server  = 10.10.4.2, 8.8.8.8

2. Create following Active Directory users...

  | Username   | Password  | Role           |
  |:-----------|:----------|:---------------|
  | Jason M.   | qwerty    | Administrator  |
  | Martin J.  | apple     | Standard       |
  | Shiela D.  | test      | Standard       |
  | Mark       | cupcake   | Standard       |
  | SQL_srv    | batman    | Administrator  |
  | Joshua     | cupcake   | Standard       |
  | DC-Admin   | advance!  | Administrator  |

3. Additional things to remember after installation ...
  
  - Ensure that the Windows Defender Firewall is Off
  - Ensure that the password complexity is not set
  - Server roles configured: IIS, FTP, SQL, DNS, AD DS
  - Configured WampServer and a WordPress site at `http://localhost:8080/DVWA/login.php` (admin/password)



# Windows 10/11 Enterprice Machine Config (Active Directory)

1. Setup machine with following settings...

  + Machine name          = WINDOWS10/11
  + Username              = Mark
  + Password              = cupcake
  + IP address            = 10.10.4.128
  + Subnet mask           = 255.255.255.0
  + Default gateway       = 10.10.4.2
  + Preferred DNS server  = 10.10.4.22, 10.10.4.2

2. Create following user...

  | Username | Password | Role                    |
  |:---------|:---------|:------------------------|
  | (none)   | (none)   | AD machine owner: Mark  |

3. Additional things to remember after installation ...
  
  - Ensure that the Windows Defender Firewall is Off
  - Ensure that the password complexity is not set



# Windows Server 2019 Standard Edition

1. Setup machine with following settings...

  + Machine name          = SERVER2019
  + Username              = Administrator
  + Password              = Pa$$w0rd
  + IP address            = 10.10.4.19
  + Subnet mask           = 255.255.255.0
  + Default gateway       = 10.10.4.2
  + Preferred DNS server  = 10.10.4.2, 8.8.8.8

2. Create following users...

  | Username | Password | Role          |
  |:---------|:---------|:--------------|
  | Martin   | apple    | Standard      |
  | Jason    | qwerty   | Administrator |
  | Shiela   | test     | Standard      |

3. Additional things to remember after installation ...
  
  - Ensure that the Windows Defender Firewall is Off
  - Ensure that the password complexity is not set
  - Websites configured :
    + http://www.goodshopping.com
    + http://www.moviescope.com



# Windows Server 2019 Standard Edition (Active Directory)

1. Setup machine with following settings...

  + Machine name          = SERVER2019AD
  + Username              = SQL_srv
  + Password              = batman
  + IP address            = 10.10.4.38
  + Subnet mask           = 255.255.255.0
  + Default gateway       = 10.10.4.2
  + Preferred DNS server  = 10.10.4.22, 10.10.4.2

2. Create following user...

  | Username | Password | Role                        |
  |:---------|:---------|:----------------------------|
  | (none)   | (none)   | AD service account: SQL_srv |

3. Additional things to remember after installation ...
  
  - Ensure that the Windows Defender Firewall is Off
  - Ensure that the password complexity is not set