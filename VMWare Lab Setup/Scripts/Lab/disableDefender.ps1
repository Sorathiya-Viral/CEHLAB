# ====================================================================================================
# Description   : This PowerShell script disables Windows Defender by modifying registry keys.
#                 It can also revert the changes made by the script. The script creates a backup of
#                 the original registry values before applying changes, allowing for restoration if
#                 needed.
# OS            : Support Windows VMs ( Tested : Windows 10, Windows 11 )
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 1-Dec-2026
# ====================================================================================================

param(
    [ValidateSet("Apply","Revert")]
    [string]$Action = "Apply"
)

# Ensure elevated
if (-not ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    Write-Error "Run this script as Administrator."
    exit 1
}

$basePolicies = "HKLM:\SOFTWARE\Policies\Microsoft\Windows Defender"
$rtKey       = Join-Path $basePolicies "Real-Time Protection"
$sigKey      = Join-Path $basePolicies "Signature Updates"
$spynetKey   = Join-Path $basePolicies "SpyNet"
$backupFile  = ".\defender_registry_backup_{0}.csv" -f (Get-Date -Format "yyyyMMdd_HHmmss")

# Values to set when applying (DWORD = 1 to disable; some keys may be nonstandard but mirror common tweaks)
$valuesToSet = @{
    $basePolicies = @{
        "DisableAntiSpyware"             = 1
        "DisableAntiVirus"               = 1
        "DisableSpecialRunningModes"     = 1
        "DisableRoutineTakingAction"     = 1
        "ServiceKeepAlive"               = 1
    }
    $rtKey = @{
        "DisableBehaviorMonitoring"      = 1
        "DisableOnAccessProtection"      = 1
        "DisableScanOnRealtimeEnable"    = 1
        "DisableRealtimeMonitoring"      = 1
    }
    $sigKey = @{
        "ForceUpdateFromAUA"             = 1
        "SignatureUpdate"                = 1
    }
    $spynetKey = @{
        "DisableBlockFirstSeen"          = 1
    }
}

function Backup-Existing {
    $rows = @()
    foreach ($k in $valuesToSet.Keys) {
        foreach ($name in $valuesToSet[$k].Keys) {
            $exists = Test-Path $k
            $current = $null
            if ($exists) {
                try { $current = (Get-ItemProperty -Path $k -Name $name -ErrorAction Stop).$name } catch { $current = $null }
            }
            $rows += [PSCustomObject]@{
                Key   = $k
                Name  = $name
                Value = $current
            }
        }
    }
    $rows | Export-Csv -Path $backupFile -NoTypeInformation -Encoding UTF8
    Write-Host "Backup written to $backupFile"
}

function Apply-Changes {
    Backup-Existing
    foreach ($k in $valuesToSet.Keys) {
        if (-not (Test-Path $k)) { New-Item -Path $k -Force | Out-Null }
        foreach ($name in $valuesToSet[$k].Keys) {
            New-ItemProperty -Path $k -Name $name -PropertyType DWord -Value $valuesToSet[$k][$name] -Force | Out-Null
            Write-Host "Set $k\$name = $($valuesToSet[$k][$name])"
        }
    }
    Write-Host "Changes applied. Restart Explorer or reboot to apply."
}

function Revert-Changes {
    # Reads backup CSV and attempts to restore original values; if original was empty, deletes the property.
    if (-not (Test-Path $backupFile)) {
        $possibleBackups = Get-ChildItem -Path . -Filter "defender_registry_backup_*.csv" | Sort-Object LastWriteTime -Descending
        if ($possibleBackups) { $backupPath = $possibleBackups[0].FullName } else { $backupPath = $null }
    } else { $backupPath = (Resolve-Path $backupFile).Path }

    if ($backupPath) {
        $rows = Import-Csv -Path $backupPath
        foreach ($r in $rows) {
            $k = $r.Key
            $name = $r.Name
            $orig = $r.Value
            if ($orig -eq "" -or $orig -eq $null) {
                try { Remove-ItemProperty -Path $k -Name $name -ErrorAction Stop; Write-Host "Removed $k\$name" } catch { }
            } else {
                try { New-ItemProperty -Path $k -Name $name -PropertyType DWord -Value ([int]$orig) -Force; Write-Host "Restored $k\$name = $orig" } catch { }
            }
        }
        Write-Host "Restore from backup completed. Restart Explorer or reboot to apply."
        return
    }

    # If no backup, attempt to remove the values we created
    foreach ($k in $valuesToSet.Keys) {
        foreach ($name in $valuesToSet[$k].Keys) {
            try { Remove-ItemProperty -Path $k -Name $name -ErrorAction Stop; Write-Host "Removed $k\$name" } catch { }
        }
        # Optionally remove empty keys
        try {
            $props = Get-ItemProperty -Path $k -ErrorAction Stop | Get-Member -MemberType NoteProperty | Select-Object -ExpandProperty Name
            if (-not $props) { Remove-Item -Path $k -Force -ErrorAction SilentlyContinue; Write-Host "Removed empty key $k" }
        } catch { }
    }
    Write-Host "Removal attempt complete. Restart Explorer or reboot to apply."
}

if ($Action -eq "Apply") { Apply-Changes } else { Revert-Changes }