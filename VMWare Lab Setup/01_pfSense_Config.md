# pfSense firewall Entrypoint Configuration

1. Download pfsense firewall .iso from officials
2. Create VM Machine using that .iso ( 3/24 GB )
3. Attach five networks to pfsense machine ( vmnet1 to vmnet5 via add option)
4. Start
5. Select Auto(UFS) , GPT Partition and install
6. After Installation ... System Setup option shown
7. Select **Assign Interfaces**
    
    + VLAN Setup = NO
    + WAN Interface = em0 = vmnet1 = Entrypoint
    + LAN Interface = em1 = vmnet2 = SIEM
    + OPT1 Interface = em2 = vmnet3 = OFFSEC
    + OPT2 Interface = em3 = vmnet4 = TRGETS
    + OPT3 Interface = em4 = vmnet5 = OTHERS

8. Select **Assign Interfaces IP**

    + Select WAN
        - Auto Configure by DHCP ?  = NO
        - IPv4 IP                   = 10.10.1.2
        - Subnet Mask               = 24 ( 255.255.255.0 )
        - IPv6                      = NO / Skip
        - Upstream Gateway          = NO / Skip
        - Enable DHCP ?             = NO ( Already have by VMWare NAT )
        - Revert HTTP ?             = NO
    
    + Select LAN
        - Auto Configure by DHCP ?  = NO
        - IPv4 IP                   = 10.10.2.2
        - Subnet Mask               = 24 ( 255.255.255.0 )
        - IPv6                      = NO / Skip
        - Upstream Gateway          = NO / Skip
        - Enable DHCP ?             = YES
            + Start                 = 10.10.2.3
            + End                   = 10.10.2.254
        - Revert HTTP ?             = NO

    + Select OPT1
        - Auto Configure by DHCP ?  = NO
        - IPv4 IP                   = 10.10.3.2
        - Subnet Mask               = 24 ( 255.255.255.0 )
        - IPv6                      = NO / Skip
        - Upstream Gateway          = NO / Skip
        - Enable DHCP ?             = YES
            + Start                 = 10.10.3.3
            + End                   = 10.10.3.254
        - Revert HTTP ?             = NO

    + Select OPT2
        - Auto Configure by DHCP ?  = NO
        - IPv4 IP                   = 10.10.4.2
        - Subnet Mask               = 24 ( 255.255.255.0 )
        - IPv6                      = NO / Skip
        - Upstream Gateway          = NO / Skip
        - Enable DHCP ?             = YES
            + Start                 = 10.10.4.3
            + End                   = 10.10.4.254
        - Revert HTTP ?             = NO

    + Select OPT3
        - Auto Configure by DHCP ?  = NO
        - IPv4 IP                   = 10.10.5.2
        - Subnet Mask               = 24 ( 255.255.255.0 )
        - IPv6                      = NO / Skip
        - Upstream Gateway          = NO / Skip
        - Enable DHCP ?             = YES
            + Start                 = 10.10.5.3
            + End                   = 10.10.5.254
        - Revert HTTP ?             = NO


9. Restart pfsense after all changes ...

10. Go to `https://10.10.2.2/` and login via `admin:pfsense` then change default password
11. Change System Domain and Host name

12. Also we can go with Setup Wizard
13. Set WAN Primary DNS `1.1.1.1`
14. Set WAN Secondary DNS `8.8.8.8`
15. Setup Timezone

16. Rename `Interface` from `Interface` Menu and save ..

    + WAN   = WAN
    + LAN   = SIEM
    + OPT1  = OFFSEC
    + OPT2  = TARGETS
    + OPT3  = OTHERS

17. Backup Configuration
18. Go to `Services > DNS Resolver` and check/enable `DNS Query Forwarding` checkbox

19. Go to `Firewall > Rules > {Each Interface}` add new rule..

    + Action            = Pass
    + Interface         = `{Interface}`
    + Address Family    = IPv4
    + Protocol          = Any
    + Source            = `{Interface} Subnets`
    + Destination       = Any
    + Description       = Allow `{Interface}` to Any

20. Check network is working or not and then attach machines as per different subnets ..

    + pfsense               = vmnet1
    + windows 10x64 ENT     = vmnet4
    + ubuntu-server         = vmnet2
    + parrot-os             = vmnet3
    + kali-os               = vmnet3
    + windows-server 2022   = vmnet4
    + windows-server 2019   = vmnet4
    + windows-AD machines   = vmnet4
    + Android               = vmnet5



## Notes

+ Not choose any Gateway IP ending with `.1` like `10.10.2.1` cause it's and IP of interface it self
+ WAN Gateway IP is 10.10.1.1   = WANGW `10.10.1.1` ( see in pfsense )
+ If network not work use `Diagnostics > DNS Lookup` , `Diagnostics > Ping` to check specific IP Status
+ If need to extend evalution version of windows run `slmgr.vbs -rearm`
+ If `slmgr.vbs -rearm` limit exeed then use `HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SoftwareProtectionPlatform` and change `SkipRearm` from 0 to 1.
+ Update pfsense if needed...
+ For Shutdown pfsense use option number `8` get to shell and command `poweroff`