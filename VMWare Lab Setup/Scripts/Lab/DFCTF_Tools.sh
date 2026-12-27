#!/bin/bash

# ====================================================================================================
# Description   : This script checks for the presence of various forensic and CTF tools on a
#                 Debian-based system and installs any that are missing. It provides a terminal-based
#                 GUI for selecting which tools to install.
# OS            : Support Debian Linux VMs ( Tested : Kali, Parrot, Ubuntu )
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 1-Dec-2026
# ====================================================================================================

# Ensure script is run with root privileges
if [ "$EUID" -ne 0 ]; then
  echo "[-] Please run as root (sudo ./script.sh)"
  exit 1
fi

# Check for dialog utility
if ! command -v dialog &>/dev/null; then
  echo "[*] 'dialog' is required for the terminal GUI. Installing it now..."
  apt-get update -y && apt-get install -y dialog
fi

TOOLS=(
  nmap wireshark tshark tcpdump aircrack-ng hydra john hashcat sqlmap
  metasploit-framework burpsuite gobuster dirb nikto netcat-traditional socat
  binwalk radare2 ghidra volatility3 sleuthkit foremost scalpel steghide
  exiftool pdf-parser ssdeep yara cuckoo exploitdb recon-ng theharvester
  dnsenum dnsrecon enum4linux smbmap rpcbind snmp lynis chkrootkit
  guymager autopsy dcfldd ddrescue plaso regripper bulk_extractor
  testdisk photorec magicrescue hashdeep truecrypt veracrypt outguess
  openstego sagemath ropper angr pwntools qiling rizin cutter klee
  peda gef checksec patchelf seccomp-tools libc-database one_gadget flare-floss
)

echo "[+] Scanning system for missing tools..."
MISSING_TOOLS=()

for tool in "${TOOLS[@]}"; do
  if ! command -v "$tool" &>/dev/null && ! dpkg -l | grep -qw "$tool"; then
    MISSING_TOOLS+=("$tool" "Missing" off)
  fi
done

if [ ${#MISSING_TOOLS[@]} -eq 0 ]; then
  dialog --title "Status" --msgbox "All forensic and CTF tools are already installed!" 8 50
  clear
  exit 0
fi

# Build dialog checklist for missing tools
CHOICES=$(dialog --stdout --title "Missing Security & Forensic Tools" \
                --checklist "Select tools to install (Use SPACE to toggle, ENTER to confirm):" \
                22 70 15 \
                "${MISSING_TOOLS[@]}")

clear

if [ -z "$CHOICES" ]; then
  echo "[!] No tools selected for installation. Exiting."
  exit 0
fi

echo "[+] Updating local package database..."
apt-get update -y

echo "[+] Installing selected tools..."
for tool in $CHOICES; do
  echo "--------------------------------------------------"
  echo "[*] Installing: $tool"
  if apt-get install -y "$tool"; then
    echo -e "[✔] \e[32m$tool installed successfully.\e[0m"
  else
    echo -e "[✖] \e[31mFailed to install $tool.\e[0m"
  fi
done

echo "--------------------------------------------------"
echo "[+] Installation process complete!"