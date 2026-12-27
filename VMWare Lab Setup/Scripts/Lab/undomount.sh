#!/usr/bin/env bash

# ====================================================================================================
# Description   : VMWare Shared Folder Un-Mount Manager
# OS            : Support Linux VMs ( Tested : Kali, Parrot, Ubuntu )
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v2.0
# Date          : 4-Dec-2025
# ====================================================================================================

set -euo pipefail

# Configuration (must match installer)
MOUNT_POINT="/mnt/hgfs"
SYSTEMD_UNIT_NAME="hgfs-mount.service"
SYSTEMD_UNIT_PATH="/etc/systemd/system/${SYSTEMD_UNIT_NAME}"
HELPER_SCRIPT="/usr/local/sbin/hgfs-mount.sh"
INSTALLER_SCRIPT="/usr/local/sbin/install-hgfs-autofs.sh"
FUSE_CONF="/etc/fuse.conf"
FUSE_OPTION_LINE="user_allow_other"

err(){ echo "ERROR: $*" >&2; exit 1; }
info(){ echo "INFO: $*"; }

# Require root
if [ "$(id -u)" -ne 0 ]; then
  err "Run as root."
fi

# 1) Stop and disable systemd service (if present)
if systemctl list-unit-files --type=service | grep -q "^${SYSTEMD_UNIT_NAME}"; then
  info "Stopping ${SYSTEMD_UNIT_NAME}..."
  systemctl stop "${SYSTEMD_UNIT_NAME}" || true
  info "Disabling ${SYSTEMD_UNIT_NAME}..."
  systemctl disable "${SYSTEMD_UNIT_NAME}" || true
else
  info "Systemd unit ${SYSTEMD_UNIT_NAME} not found or already removed."
fi

# 2) Unmount mount point if mounted
if mountpoint -q "${MOUNT_POINT}"; then
  info "Unmounting ${MOUNT_POINT}..."
  # Prefer fusermount for FUSE mounts
  if command -v fusermount >/dev/null 2>&1; then
    fusermount -u "${MOUNT_POINT}" || true
  fi
  umount "${MOUNT_POINT}" || true
  sleep 1
  # ensure no stale mount
  if mountpoint -q "${MOUNT_POINT}"; then
    err "Failed to unmount ${MOUNT_POINT}. Check mounts and try again."
  else
    info "Unmounted ${MOUNT_POINT}."
  fi
else
  info "${MOUNT_POINT} not mounted."
fi

# 3) Remove systemd unit file
if [ -f "${SYSTEMD_UNIT_PATH}" ]; then
  info "Removing systemd unit file ${SYSTEMD_UNIT_PATH}..."
  rm -f "${SYSTEMD_UNIT_PATH}"
  systemctl daemon-reload || true
else
  info "No systemd unit file at ${SYSTEMD_UNIT_PATH}."
fi

# 4) Remove helper script(s)
for f in "${HELPER_SCRIPT}" "${INSTALLER_SCRIPT}"; do
  if [ -f "${f}" ]; then
    info "Removing ${f}..."
    rm -f "${f}"
  else
    info "Not found: ${f}"
  fi
done

# 5) Remove mount point directory if empty
if [ -d "${MOUNT_POINT}" ]; then
  if [ -z "$(ls -A -- "${MOUNT_POINT}")" ]; then
    info "Removing empty mount point ${MOUNT_POINT}..."
    rmdir "${MOUNT_POINT}" || true
  else
    info "Mount point ${MOUNT_POINT} not empty; left in place."
  fi
else
  info "Mount point ${MOUNT_POINT} does not exist."
fi

# 6) Remove FUSE config line (user_allow_other) if it exactly matches and was added by installer
if [ -f "${FUSE_CONF}" ]; then
  if grep -qE "^\s*${FUSE_OPTION_LINE}\s*$" "${FUSE_CONF}"; then
    # Backup first
    cp -a "${FUSE_CONF}" "${FUSE_CONF}.bak.$(date +%s)"
    # Remove all matching lines
    sed -i.bak "/^\s*${FUSE_OPTION_LINE}\s*$/d" "${FUSE_CONF}" || true
    info "Removed '${FUSE_OPTION_LINE}' from ${FUSE_CONF}; backup saved as ${FUSE_CONF}.bak.$(date +%s)"
  else
    info "No '${FUSE_OPTION_LINE}' line in ${FUSE_CONF}."
  fi
else
  info "${FUSE_CONF} not present."
fi

# 7) Final systemd reload
systemctl daemon-reload || true

info "Undo complete."
echo
info "Summary of removed items (if present):"
echo " - Systemd unit: ${SYSTEMD_UNIT_PATH}"
echo " - Helper script(s): ${HELPER_SCRIPT}, ${INSTALLER_SCRIPT}"
echo " - Mount point (removed if empty): ${MOUNT_POINT}"
echo " - FUSE config line '${FUSE_OPTION_LINE}' removed (with backup)"
echo
info "If you created additional resources (groups, users), remove them manually."
