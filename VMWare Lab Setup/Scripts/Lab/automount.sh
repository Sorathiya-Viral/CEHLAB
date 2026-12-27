#!/usr/bin/env bash

# ====================================================================================================
# Description   : VMWare Shared Folder Mount Manager
# OS            : Support Linux VMs ( Tested : Kali, Parrot, Ubuntu )
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v2.0
# Date          : 4-Dec-2025
# ====================================================================================================


set -euo pipefail

# CONFIGURATION (change if needed)
MOUNT_POINT="/mnt/hgfs"
VMHGFS_BIN="/usr/bin/vmhgfs-fuse"   # typical path for open-vm-tools vmhgfs-fuse
FUSE_CONF="/etc/fuse.conf"
SYSTEMD_UNIT="/etc/systemd/system/hgfs-mount.service"
SCRIPT_PATH="/usr/local/sbin/hgfs-mount.sh"
FUSE_OPTION="user_allow_other"
UMASK="0022"                        # 0022 = readable by all; change to 0002 for group-write

# Helpers
err() { echo "ERROR: $*" >&2; exit 1; }
info() { echo "INFO: $*"; }

# 1) Check vmhgfs-fuse
if [ ! -x "${VMHGFS_BIN}" ]; then
  # try to locate vmhgfs-fuse in PATH
  VMHGFS_BIN=$(command -v vmhgfs-fuse || true)
  if [ -z "${VMHGFS_BIN}" ] || [ ! -x "${VMHGFS_BIN}" ]; then
    err "vmhgfs-fuse not found. Install open-vm-tools (or VMware Tools) and ensure vmhgfs-fuse is available."
  fi
fi
info "Using vmhgfs-fuse at: ${VMHGFS_BIN}"

# 2) Ensure /etc/fuse.conf contains user_allow_other
if ! grep -qE "^\s*${FUSE_OPTION}\s*$" "${FUSE_CONF}" 2>/dev/null; then
  if [ -w "${FUSE_CONF}" ] || [ ! -e "${FUSE_CONF}" ]; then
    echo "${FUSE_OPTION}" >> "${FUSE_CONF}"
    info "Appended '${FUSE_OPTION}' to ${FUSE_CONF}"
  else
    err "Cannot write ${FUSE_CONF}. Add the line '${FUSE_OPTION}' to enable allow_other for FUSE."
  fi
else
  info "${FUSE_CONF} already contains ${FUSE_OPTION}"
fi

# 3) Create mount point
if [ ! -d "${MOUNT_POINT}" ]; then
  mkdir -p "${MOUNT_POINT}"
  chmod 755 "${MOUNT_POINT}"
  chown root:root "${MOUNT_POINT}"
  info "Created ${MOUNT_POINT}"
fi

# 4) Install helper mount script (idempotent)
cat > "${SCRIPT_PATH}" <<EOF
#!/usr/bin/env bash
set -euo pipefail

MOUNT_POINT="${MOUNT_POINT}"
VMHGFS_BIN="${VMHGFS_BIN}"
FUSE_OPTS="allow_other,umask=${UMASK}"

# Unmount if already mounted
if mountpoint -q "\${MOUNT_POINT}"; then
  /bin/echo "Unmounting existing \${MOUNT_POINT}..."
  fusermount -u "\${MOUNT_POINT}" || umount "\${MOUNT_POINT}" || true
fi

# Ensure mount point exists
/bin/mkdir -p "\${MOUNT_POINT}"
/bin/chown root:root "\${MOUNT_POINT}"
/bin/chmod 755 "\${MOUNT_POINT}"

# Mount all host shares
\${VMHGFS_BIN} -o "\${FUSE_OPTS}" .host:/ "\${MOUNT_POINT}"
EOF

chmod 755 "${SCRIPT_PATH}"
chown root:root "${SCRIPT_PATH}"
info "Installed helper script at ${SCRIPT_PATH}"

# 5) Create systemd unit for automatic mount/unmount (idempotent)
cat > "${SYSTEMD_UNIT}" <<EOF
[Unit]
Description=Mount VMware HGFS shares (vmhgfs-fuse)
After=network.target vmtoolsd.service local-fs.target
Requires=vmtoolsd.service

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=${SCRIPT_PATH}
ExecStop=/bin/fusermount -u ${MOUNT_POINT} || /bin/umount ${MOUNT_POINT}
TimeoutSec=30

[Install]
WantedBy=multi-user.target
EOF

chmod 644 "${SYSTEMD_UNIT}"
info "Installed systemd unit at ${SYSTEMD_UNIT}"

# 6) Reload systemd and enable/start the service
systemctl daemon-reload
systemctl enable --now hgfs-mount.service

# 7) Verify mount
sleep 1
if mountpoint -q "${MOUNT_POINT}"; then
  info "HGFS successfully mounted at ${MOUNT_POINT}"
  mount | grep -E "${MOUNT_POINT}.*vmhgfs|vmhgfs-fuse" || true
  ls -ld "${MOUNT_POINT}"
else
  err "Mount failed. Check vmhgfs-fuse binary and vmtoolsd service logs."
fi

info "Installation complete. Shared folders are mounted read-accessible by normal users (umask=${UMASK})."
