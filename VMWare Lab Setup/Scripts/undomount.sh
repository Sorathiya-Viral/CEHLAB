#!/usr/bin/env bash
# undomount.sh

# Description   : Undo the automount setup for VMware Shared Folders in a Linux VMs
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 12-Dec-2025

set -euo pipefail

# CONFIG
MOUNT_POINT="/mnt/hgfs"
SYSTEMD_UNIT="/etc/systemd/system/vmhgfs-mount.service"
BACKUP_DIR="/var/backups/automnt-undo"
LOG_PREFIX="automnt-undo"

log(){ printf '%s\n' "$*"; }
step(){ printf '%s: %s\n' "$LOG_PREFIX" "$*"; }

if [ "$(id -u)" -ne 0 ]; then
  echo "Run as root (sudo)." >&2
  exit 1
fi

mkdir -p "$BACKUP_DIR"

step "Stopping and disabling systemd unit (if exists)..."
if systemctl list-unit-files | grep -q '^vmhgfs-mount.service'; then
  systemctl stop vmhgfs-mount.service 2>/dev/null || true
  systemctl disable vmhgfs-mount.service 2>/dev/null || true
  step "Unit stopped and disabled."
else
  step "No vmhgfs-mount.service present; skipping stop/disable."
fi

step "Attempting to unmount ${MOUNT_POINT} (if mounted)..."
if mount | grep -q " ${MOUNT_POINT} "; then
  umount "${MOUNT_POINT}" || {
    step "Forced lazy unmount attempt..."
    umount -l "${MOUNT_POINT}" || true
  }
  step "Unmounted ${MOUNT_POINT}."
else
  step "${MOUNT_POINT} not mounted; skipping unmount."
fi

step "Removing systemd unit file (backup first if present)..."
if [ -f "$SYSTEMD_UNIT" ]; then
  ts=$(date +%Y%m%d-%H%M%S)
  cp -a "$SYSTEMD_UNIT" "${BACKUP_DIR}/vmhgfs-mount.service.bak.$ts"
  rm -f "$SYSTEMD_UNIT"
  systemctl daemon-reload
  step "Unit file backed up to ${BACKUP_DIR} and removed."
else
  step "No unit file at ${SYSTEMD_UNIT}; nothing to remove."
fi

step "Restoring /etc/fuse.conf default comment (ensure user_allow_other remains commented)..."
if [ -f /etc/fuse.conf ]; then
  # Comment any user_allow_other line
  sed -i.bak -e 's/^[[:space:]]*user_allow_other/#user_allow_other/' /etc/fuse.conf || true
  cp -a /etc/fuse.conf "${BACKUP_DIR}/fuse.conf.bak.$(date +%Y%m%d-%H%M%S)"
  step "/etc/fuse.conf updated and backup saved to ${BACKUP_DIR}."
else
  step "/etc/fuse.conf not present; nothing to change."
fi

step "Cleaning up mount point directory if it is empty and owned by root..."
if [ -d "${MOUNT_POINT}" ]; then
  # only remove if empty and root-owned to avoid deleting user data
  if [ "$(ls -A "${MOUNT_POINT}" 2>/dev/null | wc -l)" -eq 0 ] && [ "$(stat -c %u "${MOUNT_POINT}")" -eq 0 ]; then
    rmdir "${MOUNT_POINT}" && step "Removed empty mount point ${MOUNT_POINT}."
  else
    step "${MOUNT_POINT} not empty or not root-owned; leaving in place."
  fi
else
  step "Mount point ${MOUNT_POINT} does not exist; nothing to do."
fi

step "Final notes:"
step "- Packages (open-vm-tools, fuse) were NOT removed to avoid breaking other functionality."
step "- Backups saved to ${BACKUP_DIR} for unit and fuse.conf."
step "- To fully remove packages, run appropriate package manager commands manually."

exit 0