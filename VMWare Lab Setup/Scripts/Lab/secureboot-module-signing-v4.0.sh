#!/bin/bash

# ====================================================================================================
# Description   : Enterprise Secure Boot + VMware Module Signer & Manager
# OS            : Ubuntu 20.04/22.04 LTS Host Only
# VMWare        : VMWare Workstation Pro 25H2 ( Supported Version : >16.5 )
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v4.0 (High-UX, Postinst-Safe, Script-Compliant)
# Date          : 12-Sep-2025
# ====================================================================================================

set -euo pipefail

# ────────────── COLORS ──────────────
use_colors=true
if [[ ! -t 1 || "${TERM:-}" == "dumb" ]]; then use_colors=false; fi
if $use_colors; then
  RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'; BLUE='\033[0;34m'
  MAGENTA='\033[0;35m'; CYAN='\033[0;36m'; NC='\033[0m'; BOLD='\033[1m'
else
  RED=''; GREEN=''; YELLOW=''; BLUE=''; MAGENTA=''; CYAN=''; NC=''; BOLD=''
fi

# ────────────── CONFIG ──────────────
KEY_DIR="/root/mok-keys"
KEY_NAME="MOK.priv"
CERT_NAME="MOK.der"
CN="Ubuntu Desktop 24 LTS Custom Key"
MODULES_TO_LOAD=("vmmon" "vmnet")
LOG_FILE="/var/log/secureboot-module-manager.log"
AUTOSIGN="/etc/kernel/postinst.d/99-sign-external-modules"

# ────────────── UX UTILITIES ──────────────
init_logging() {
  # tee output to log, but do NOT clear the terminal (preserves user scrollback)
  exec > >(tee -a "$LOG_FILE") 2>&1
  echo -e "\n${YELLOW}${BOLD}"
  echo "╔════════════════════════════════════════════════════════════════════════╗"
  echo -e "║${NC}${BLUE}${BOLD} Secure Boot Module Manager v4.0 - Enterprise Edition ${NC}${YELLOW}${BOLD}              	 ║"
  echo -e "║${NC}${RED} $(date) ${NC}${YELLOW}${BOLD}                     			 ║"
  echo "╚════════════════════════════════════════════════════════════════════════╝"
  echo -e "${NC}\n"
}

print_section() {
  echo -e "\n${MAGENTA}${BOLD}[*] ${BLUE}${BOLD}$1${NC}\n"
}

print_status() {
  local level="${1:-INFO}"
  local msg="${2:-}"
  case "$level" in
    SUCCESS) echo -e "${GREEN}${BOLD}[✓ SUCCESS]${NC} $msg";;
    WARNING) echo -e "${YELLOW}${BOLD}[! WARNING]${NC} $msg";;
    ERROR)   echo -e "${RED}${BOLD}[✗ ERROR]${NC} $msg";;
    INFO)    echo -e "${CYAN}${BOLD}[i INFO]${NC} $msg";;
    ACTION)  echo -e "${BLUE}${BOLD}[⚡ ACTION]${NC} $msg";;
    *)       echo -e "[$level] $msg";;
  esac
}

require_root() {
  if [[ $EUID -ne 0 ]]; then
    print_status "ERROR" "Must run as root"
    exit 1
  fi
}

# ────────────── FUNCTIONAL BLOCKS ──────────────
install_packages() {
  print_section "Dependency Installation"
  # Upgraded to apt-get to suppress CLI warnings in scripts
  apt-get update -qq && apt-get install -yq mokutil openssl linux-headers-"$(uname -r)" \
    || { print_status "ERROR" "Package install failed"; exit 1; }
  print_status "SUCCESS" "Required packages are installed"
}

generate_keys() {
  print_section "Key Generation & Protection"
  # Restrict directory access as well as the key itself
  mkdir -p "$KEY_DIR" && chmod 700 "$KEY_DIR"
  cd "$KEY_DIR"
  
  if [[ -f $KEY_NAME && -f $CERT_NAME ]]; then
    print_status "INFO" "Key & certificate already exist in: ${BOLD}$KEY_DIR${NC}"
  else
    openssl req -new -x509 -newkey rsa:4096 -keyout "$KEY_NAME" \
      -outform DER -out "$CERT_NAME" -nodes -days 36500 \
      -subj "/CN=$CN/" && chmod 600 "$KEY_NAME"
    print_status "SUCCESS" "New MOK key pair generated"
    echo -e "${YELLOW}→ Key Path   :${NC} ${BOLD}$KEY_DIR/$KEY_NAME${NC}"
    echo -e "${YELLOW}→ Cert Path  :${NC} ${BOLD}$KEY_DIR/$CERT_NAME${NC}"
    echo -e "${YELLOW}→ Common Name:${NC} ${BOLD}$CN${NC}\n"
  fi
}

enroll_key() {
  print_section "MOK Enrollment"
  if mokutil --list-enrolled | grep -q "$CN"; then
    print_status "INFO" "MOK key enrolled: $CN"
  else
    mokutil --import "$KEY_DIR/$CERT_NAME" \
      && print_status "ACTION" "Enrollment request queued. Please reboot." \
      && echo -e "${YELLOW}⚠ After reboot:${NC} Use the blue MOK Manager screen to enroll the key: ${BOLD}$CN${NC}\n"
    exit 0
  fi
}

sign_modules() {
  print_section "Kernel Module Signing"
  local kver
  kver="$(uname -r)"
  local signer="/usr/src/linux-headers-$kver/scripts/sign-file"
  local modules_to_sign=( 
    "/lib/modules/$kver/misc/vmmon.ko" 
    "/lib/modules/$kver/misc/vmnet.ko" 
  )

  [[ -x "$signer" ]] || { print_status "ERROR" "sign-file not found at $signer"; exit 1; }
  
  if [[ ! -d "/lib/modules/$kver/misc" ]]; then
    print_status "WARNING" "Expected /misc directory for VMware modules is missing"
    return 1
  fi

  for mod in "${modules_to_sign[@]}"; do
    if [[ -f "$mod" ]]; then
      "$signer" sha256 "$KEY_DIR/$KEY_NAME" "$KEY_DIR/$CERT_NAME" "$mod" \
        && print_status "SUCCESS" "Signed module: ${BOLD}$mod${NC}" \
        || print_status "ERROR" "Could not sign: $mod"
    else
      print_status "WARNING" "Missing module: $mod"
    fi
  done
  depmod -a && print_status "INFO" "depmod updated"
}

load_modules() {
  print_section "Module Loading"
  for mod in "${MODULES_TO_LOAD[@]}"; do
    if lsmod | grep -q "^$mod\b"; then
      print_status "INFO" "$mod is ALREADY loaded"
    else
      modprobe "$mod" \
        && print_status "SUCCESS" "$mod loaded" \
        || print_status "ERROR" "Failed to load: $mod"
    fi
  done
}

setup_autosign() {
  print_section "Postinst Auto-Sign Hook"
  # Escaped variables ensure the script creates logic that runs LATER during a kernel update
  cat > "$AUTOSIGN" <<EOF
#!/bin/bash
# Automatically triggered by kernel postinst framework

# \$1 is the new kernel version passed by dpkg/apt. Fallback to uname -r if empty.
KVER="\$1"
[[ -z "\$KVER" ]] && KVER="\$(uname -r)"

KEY="$KEY_DIR/$KEY_NAME"
CERT="$KEY_DIR/$CERT_NAME"
SIGNER="/usr/src/linux-headers-\$KVER/scripts/sign-file"

# Dynamically target the modules for the NEW kernel
MODULES=( "/lib/modules/\$KVER/misc/vmmon.ko" "/lib/modules/\$KVER/misc/vmnet.ko" )

# Only sign if the module actually exists for the new kernel
for mod in "\${MODULES[@]}"; do
  if [[ -f "\$mod" ]]; then
    "\$SIGNER" sha256 "\$KEY" "\$CERT" "\$mod"
  fi
done
EOF
  chmod 700 "$AUTOSIGN"
  print_status "SUCCESS" "Auto-sign hook installed: $AUTOSIGN"
}

verify_system() {
  print_section "System Verification"
  local kver
  kver="$(uname -r)"
  local modules_to_verify=( 
    "/lib/modules/$kver/misc/vmmon.ko" 
    "/lib/modules/$kver/misc/vmnet.ko" 
  )

  if mokutil --sb-state | grep -q enabled; then
    print_status "INFO" "Secure Boot: ENABLED"
  else
    print_status "WARNING" "Secure Boot: DISABLED"
  fi

  if mokutil --list-enrolled | grep -q "$CN"; then
    print_status "INFO" "MOK key is ENROLLED: ${BOLD}$CN${NC}"
  else
    print_status "WARNING" "MOK key NOT found (run --enroll-only)"
  fi

  echo -e "\n${CYAN}${BOLD}[i Module Signatures]${NC}"
  for mod in "${modules_to_verify[@]}"; do
    if [[ -f "$mod" ]]; then
      local sig
      sig=$(modinfo -F signer "$mod" 2>/dev/null || true)
      if [[ -n "$sig" ]]; then
        echo -e "  ${GREEN}${BOLD}✓${NC} $mod → signed by: ${BOLD}$sig${NC}"
      else
        echo -e "  ${RED}${BOLD}✗${NC} $mod → NOT signed"
      fi
    else
      echo -e "  ${YELLOW}${BOLD}?${NC} $mod → missing"
    fi
  done
  echo
}

rebuild_vmware_modules() {
  print_section "VMware Module Rebuild"
  vmware-modconfig --console --install-all \
    && print_status "SUCCESS" "VMware modules rebuilt" \
    || { print_status "ERROR" "vmware-modconfig failed"; exit 1; }
}

auto_mode() {
  print_section "AUTO Mode Execution"
  local kver
  kver="$(uname -r)"
  if [[ ! -f "/lib/modules/$kver/misc/vmmon.ko" || ! -f "/lib/modules/$kver/misc/vmnet.ko" ]]; then
    print_status "INFO" "VMware modules missing. Auto-rebuild invoked."
    rebuild_vmware_modules
  fi
  sign_modules
  load_modules
  setup_autosign
  verify_system
}

# ────────────── HELP ──────────────
show_help() {
  echo -e "\n${BLUE}${BOLD}Secure Boot Module Manager ${GREEN}${BOLD}v4.0${NC}"
  echo -e "${BLUE}${BOLD}All Rights Reserved : ${GREEN}${BOLD}Sileosec Inc.${NC}\n"
  echo -e "${BOLD}Usage: ${CYAN}./secureboot-module-manager.sh [option]${NC}\n"
  echo -e "${MAGENTA}${BOLD}Available Options:${NC}"
  echo -e "  ${GREEN}${BOLD}(no option)${NC}       Install dependencies, generate keys, enroll MOK"
  echo -e "  ${GREEN}${BOLD}--setup${NC}           Post-reboot config: sign → load → autosign"
  echo -e "  ${GREEN}${BOLD}--auto${NC}            Auto-detect → rebuild → sign → load → verify"
  echo -e "  ${GREEN}${BOLD}--verify${NC}          Check Secure Boot/MOK/module signatures"
  echo -e "  ${GREEN}${BOLD}--sign-only${NC}       Only sign VMware modules"
  echo -e "  ${GREEN}${BOLD}--load-only${NC}       Only load modules (must be signed)"
  echo -e "  ${GREEN}${BOLD}--enroll-only${NC}     Re-send key for MOK enrollment"
  echo -e "  ${GREEN}${BOLD}--rebuild-vmware${NC}  Force rebuild of vmmon/vmnet modules"
  echo -e "  ${GREEN}${BOLD}--help, -h${NC}        Show this help message\n"
}

# ────────────── MAIN ──────────────
main() {
  require_root
  case "${1:-}" in
    --no-color)
      use_colors=false
      RED=''; GREEN=''; YELLOW=''; BLUE=''; MAGENTA=''; CYAN=''; NC=''; BOLD=''
      shift; main "$@"
      ;;
    --setup)          init_logging; sign_modules; load_modules; setup_autosign; verify_system ;;
    --enroll-only)    init_logging; enroll_key ;;
    --sign-only)      init_logging; sign_modules ;;
    --load-only)      init_logging; load_modules ;;
    --verify)         init_logging; verify_system ;;
    --rebuild-vmware) init_logging; rebuild_vmware_modules ;;
    --auto)           init_logging; auto_mode ;;
    --help|-h)        show_help ;;
    *)                init_logging; install_packages; generate_keys; enroll_key ;;
  esac
}
main "$@"
