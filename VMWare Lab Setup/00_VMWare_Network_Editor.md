# VMWare Network Configuration ( Version >= 17 Pro )

## Virtual Network Editor

1. Remove all network esc. vmnet0 ( Bridged )
2. Add network

    + vmnet0 ( Bridged )                                = Default by VMWare
    + vmnet1 ( NAT , DHCP , 10.10.1.0/24 )              = Main Network Entrypoint for Intranet **( Un-Check : "Connnect a Host Virtual Adapter to these Network" Option )**
    + vmnet2 ( HOST ONLY , No DHCP , 10.10.2.0/24 )     = SIEM/Defense Management Subnet
    + vmnet3 ( HOST ONLY , No DHCP , 10.10.3.0/24 )     = Offensive Subnet
    + vmnet4 ( HOST ONLY , No DHCP , 10.10.4.0/24 )     = Target Subnet
    + vmnet5 ( HOST ONLY , No DHCP , 10.10.5.0/24 )     = Other Testing Machines

3. Save & Restart System
4. Confirm setup by command `ifconfig` ( vmnet1 must not visible in output )