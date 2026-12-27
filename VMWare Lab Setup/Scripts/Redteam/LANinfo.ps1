# ====================================================================================================
# Description   : LAN Discovery Script
# Tools         : Powershell version 7+
# OS            : Windows
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 12-Sep-2025
# ====================================================================================================


# Set your LAN subnet here (modify as needed)
$Subnet = "10.10.1."

# Generate IP addresses for the subnet to scan
$IPs = 1..65 | ForEach-Object { "$Subnet$_" }

# Get IP addresses from ARP cache (live hosts known on local LAN)
$arpTableIPs = arp.exe -a | ForEach-Object {
    if ($_ -match '(\d{1,3}(\.\d{1,3}){3})') { $matches[1] }
} | Sort-Object -Unique

# Combine ARP-detected IPs and subnet IPs to cover all possible hosts
$allScanIPs = $IPs + $arpTableIPs | Sort-Object -Unique

# Scan hosts in parallel with limited concurrency for performance
$Results = $allScanIPs | ForEach-Object -Parallel {
    # Access pipeline variable directly as input IP
    $ip = $_

    # Test common open ports: 22 (SSH) for Linux, 445 (SMB) for Windows
    $tcpCheck = Test-NetConnection -ComputerName $ip -Port 22 -InformationLevel Quiet -WarningAction SilentlyContinue
    if (-not $tcpCheck) {
        $tcpCheck = Test-NetConnection -ComputerName $ip -Port 445 -InformationLevel Quiet -WarningAction SilentlyContinue
    }

    # Check if IP is present in ARP cache (layer 2 alive)
    $arpList = $using:arpTableIPs
    $isUp = $tcpCheck -or $arpList -contains $ip

    if ($isUp) {
        # Resolve hostname via DNS (fail gracefully)
        $hostname = try { (Resolve-DnsName $ip -ErrorAction SilentlyContinue).NameHost } catch { "" }

        # Retrieve MAC address from ARP cache entry for the IP
        $macEntry = (arp.exe -a | Select-String " $ip\s")
        $mac = if ($macEntry) { ($macEntry -split '\s+')[-2] } else { "" }

        # Attempt to get Active Directory domain name (if applicable)
        $domain = try { ([System.DirectoryServices.ActiveDirectory.Domain]::GetCurrentDomain()).Name } catch { "" }

        # Output device info object
        [PSCustomObject]@{
            HostName  = $hostname
            IPAddress = $ip
            MAC       = $mac
            Domain    = $domain
            Status    = 'Up'
        }
    }
} -ThrottleLimit 32 | Where-Object { $_ } # Filter out null results

# Show results in formatted table for readability
$Results | Format-Table -AutoSize

# Optionally export results to a CSV file for auditing or reporting
if ($Results) {
    $Results | Export-Csv -Path .\LAN_Devices_Status.csv -NoTypeInformation
    Write-Host "Scan complete. Results saved to LAN_Devices_Status.csv"
} else {
    Write-Host "No live hosts detected."
}
