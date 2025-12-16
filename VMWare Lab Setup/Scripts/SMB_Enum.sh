#!/bin/bash

# ====================================================================================================
# Description   : SMB Enumerator / General Port Scanner across subnet
# Tools         : Nmap with NSE Engine
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 16-Dec-2025
# ====================================================================================================


# Configuration
TARGET_RANGE="10.10.4.0/24"
OUTPUT_DIR="$HOME/enum_results"
TIMESTAMP=$(date +%Y%m%d_%H%M%S)
LOG_FILE="${OUTPUT_DIR}/enum_${TIMESTAMP}.log"
PORTS="21,22,23,80,443,445,3389,8080"
SMB_SCRIPTS="smb-os-discovery,smb-enum-shares,smb-enum-users"
HTTP_SCRIPTS="http-enum,http-methods,http-title"
VERSION_SCAN_OPTS="-sV --version-intensity 9"
AGGRESSIVE_OPTS="-T4 -A"

# Create output directory
mkdir -p "${OUTPUT_DIR}"

# Log header
{
  echo "Network Enumeration Script"
  echo "Target: ${TARGET_RANGE}"
  echo "Ports: ${PORTS}"
  echo "Started: $(date)"
  echo "----------------------------------------"
} | tee -a "${LOG_FILE}"

# 1. Host Discovery (Ping Sweep)
echo "Performing host discovery (ping sweep)..." | tee -a "${LOG_FILE}"
nmap -sn "${TARGET_RANGE}" -oG "${OUTPUT_DIR}/hosts_${TIMESTAMP}.grep" | tee -a "${LOG_FILE}"
grep "Up" "${OUTPUT_DIR}/hosts_${TIMESTAMP}.grep" | cut -d' ' -f2 > "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 2. Port Scanning (Fast)
echo "Performing fast port scanning on alive hosts..." | tee -a "${LOG_FILE}"
while read -r ip; do
  echo "Scanning ${ip}..." | tee -a "${LOG_FILE}"
  nmap -p "${PORTS}" -T4 "${ip}" -oN "${OUTPUT_DIR}/fast_scan_${ip}_${TIMESTAMP}.txt" | tee -a "${LOG_FILE}"
done < "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 3. Service and Version Detection
echo "Performing service and version detection on alive hosts..." | tee -a "${LOG_FILE}"
while read -r ip; do
  echo "Version scan on ${ip}..." | tee -a "${LOG_FILE}"
  nmap -p "${PORTS}" ${VERSION_SCAN_OPTS} "${ip}" -oN "${OUTPUT_DIR}/version_scan_${ip}_${TIMESTAMP}.txt" | tee -a "${LOG_FILE}"
done < "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 4. SMB Enumeration (if port 445 is open)
echo "Performing SMB enumeration on alive hosts with port 445 open..." | tee -a "${LOG_FILE}"
while read -r ip; do
  if grep -q "445/open" "${OUTPUT_DIR}/fast_scan_${ip}_${TIMESTAMP}.txt"; then
    echo "SMB scan on ${ip}..." | tee -a "${LOG_FILE}"
    nmap -p 445 --script="${SMB_SCRIPTS}" "${ip}" -oN "${OUTPUT_DIR}/smb_scan_${ip}_${TIMESTAMP}.txt" | tee -a "${LOG_FILE}"
  fi
done < "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 5. HTTP Enumeration (if ports 80,443,8080 are open)
echo "Performing HTTP enumeration on alive hosts with web ports open..." | tee -a "${LOG_FILE}"
while read -r ip; do
  if grep -q "80/open\|443/open\|8080/open" "${OUTPUT_DIR}/fast_scan_${ip}_${TIMESTAMP}.txt"; then
    echo "HTTP scan on ${ip}..." | tee -a "${LOG_FILE}"
    nmap -p 80,443,8080 --script="${HTTP_SCRIPTS}" "${ip}" -oN "${OUTPUT_DIR}/http_scan_${ip}_${TIMESTAMP}.txt" | tee -a "${LOG_FILE}"
  fi
done < "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 6. Aggressive Scan (Optional: For selected hosts)
echo "Performing aggressive scan on alive hosts (optional, may be skipped for large networks)..." | tee -a "${LOG_FILE}"
while read -r ip; do
  echo "Aggressive scan on ${ip} (this may take time)..." | tee -a "${LOG_FILE}"
  nmap ${AGGRESSIVE_OPTS} "${ip}" -oN "${OUTPUT_DIR}/aggressive_scan_${ip}_${TIMESTAMP}.txt" | tee -a "${LOG_FILE}"
done < "${OUTPUT_DIR}/alive_hosts_${TIMESTAMP}.txt"

# 7. Summary
{
  echo "----------------------------------------"
  echo "Enumeration completed."
  echo "Results are stored in: ${OUTPUT_DIR}"
  echo "Finished: $(date)"
} | tee -a "${LOG_FILE}"

