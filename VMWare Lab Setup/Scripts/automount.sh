#!/usr/bin/env bash
# automount.sh

# Description   : Automount VMware Shared Folders in a Linux VMs using vmhgfs-fuse and systemd
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 12-Dec-2025


set -euo pipefail

# Config
USERNAME="secureo"                                              # EDIT this to your target non-root username
MOUNT_POINT="/mnt/hgfs"
SYSTEMD_UNIT="/etc/systemd/system/vmhgfs-mount.service"
REQ_PKGS_PREF="open-vm-tools open-vm-tools-desktop fuse3"       # prefer fuse3 where possible
REQ_PKGS_FALLBACK="open-vm-tools open-vm-tools-desktop fuse"    # fallback to fuse if fuse3 not available instead

log(){ printf '%s\n' "$*"; }
step(){ printf 'Step %s: %s\n' "$1" "$2"; }

# require root
if [ "$(id -u)" -ne 0 ]; then
  log "Run as root (sudo)."; exit 1
fi

# user exists?
if ! id -u "$USERNAME" >/dev/null 2>&1; then
  log "User '$USERNAME' not found. Edit USERNAME in the script."; exit 2
fi
UID_NUM=$(id -u "$USERNAME")
GID_NUM=$(id -g "$USERNAME")

# helper: distro detection
is_debian_family() { [ -f /etc/debian_version ]; }

# Step 1: check basic environment
step "1/9" "Checking environment and prerequisites..."
if ! is_debian_family; then
  log "Unsupported distro for automated install. This script targets Debian/Ubuntu family."
  log "For RPM-based systems adapt package manager commands as noted in comments."
  exit 3
fi

# Step 2: install packages if missing
step "2/9" "Installing required packages (preferred then fallback if needed)..."
# detect if installed already (quick check)
missing_pkgs=""
for pkg in open-vm-tools; do
  if ! dpkg -s "$pkg" >/dev/null 2>&1; then missing_pkgs=1; fi
done

if [ -z "${missing_pkgs:-}" ]; then
  step "2/9" "open-vm-tools already installed; continuing."
else
  apt-get update -y
  set +e
  apt-get install -y --no-install-recommends $REQ_PKGS_PREF
  rc=$?
  set -e
  if [ $rc -ne 0 ]; then
    step "2/9" "Preferred package set failed (possible fuse/fuse3 conflict). Attempting fallback."
    apt-get --fix-broken install -y || true
    apt-get install -y --no-install-recommends $REQ_PKGS_FALLBACK
  fi
fi

# Step 3: ensure vmhgfs-fuse exists
step "3/9" "Verifying vmhgfs-fuse binary is available..."
if ! command -v vmhgfs-fuse >/dev/null 2>&1; then
  log "vmhgfs-fuse not found. Ensure open-vm-tools-desktop or vmhgfs-fuse package is available in your repo."
  exit 4
fi
step "3/9" "vmhgfs-fuse found at $(command -v vmhgfs-fuse)."

# Step 4: prepare mount point
step "4/9" "Creating mount point ${MOUNT_POINT} with secure perms..."
if [ -d "$MOUNT_POINT" ]; then
  step "4/9" "Mount point exists; ensuring ownership/mode."
else
  mkdir -p "$MOUNT_POINT"
  step "4/9" "Created ${MOUNT_POINT}."
fi
chown root:root "$MOUNT_POINT"
chmod 0755 "$MOUNT_POINT"

# Step 5: secure fuse.conf
step "5/9" "Ensuring /etc/fuse.conf keeps user_allow_other disabled by default..."
if [ -f /etc/fuse.conf ]; then
  sed -i 's/^[[:space:]]*user_allow_other/#user_allow_other/' /etc/fuse.conf || true
else
  echo "# FUSE config" > /etc/fuse.conf
  echo "# user_allow_other intentionally disabled for security" >> /etc/fuse.conf
fi

# Step 6: write systemd unit (idempotent)
step "6/9" "Writing systemd unit ${SYSTEMD_UNIT} (will not overwrite if identical)..."
unit_content=$(
cat <<UNIT
[Unit]
Description=Mount VMware Shared Folders (vmhgfs-fuse) for user ${USERNAME}
After=network.target open-vm-tools.service
Requires=open-vm-tools.service

[Service]
Type=oneshot
ExecStart=/usr/bin/vmhgfs-fuse .host:/ ${MOUNT_POINT} -o uid=${UID_NUM},gid=${GID_NUM},default_permissions
ExecStop=/bin/umount ${MOUNT_POINT}
RemainAfterExit=yes

[Install]
WantedBy=multi-user.target
UNIT
)

# write only if differs or missing
if [ -f "$SYSTEMD_UNIT" ]; then
  existing=$(sed -n '1,200p' "$SYSTEMD_UNIT" || true)
  if [ "$existing" != "$unit_content" ]; then
    step "6/9" "Existing unit differs — backing up and replacing."
    cp -a "$SYSTEMD_UNIT" "${SYSTEMD_UNIT}.bak.$(date +%s)"
    printf "%s" "$unit_content" > "$SYSTEMD_UNIT"
    chmod 644 "$SYSTEMD_UNIT"
    systemctl daemon-reload
  else
    step "6/9" "Unit already present and up-to-date."
  fi
else
  printf "%s" "$unit_content" > "$SYSTEMD_UNIT"
  chmod 644 "$SYSTEMD_UNIT"
  systemctl daemon-reload
  step "6/9" "Unit written."
fi

# Step 7: enable service (idempotent)
step "7/9" "Enabling and starting vmhgfs-mount.service (idempotent)..."
systemctl enable vmhgfs-mount.service >/dev/null 2>&1 || true
systemctl start vmhgfs-mount.service >/dev/null 2>&1 || true

# Step 8: verify mount (attempt direct mount test if needed)
step "8/9" "Verifying mount at ${MOUNT_POINT}..."
mounted=false
if mount | grep -q " ${MOUNT_POINT} "; then
  mounted=true
fi

if ! $mounted; then
  step "8/9" "Service did not create a mount yet — attempting manual test to capture errors..."
  # attempt foreground test to show errors; not fatal
  if /usr/bin/vmhgfs-fuse .host:/ "${MOUNT_POINT}" -o uid=${UID_NUM},gid=${GID_NUM},default_permissions >/dev/null 2>&1; then
    mounted=true
    step "8/9" "Manual mount succeeded."
  else
    step "8/9" "Manual mount attempt failed — collecting diagnostic info."
    err_out=$(/usr/bin/vmhgfs-fuse .host:/ "${MOUNT_POINT}" -o uid=${UID_NUM},gid=${GID_NUM},default_permissions -f 2>&1 || true)
    log "Diagnostic: vmhgfs-fuse foreground output:"
    printf '%s\n' "$err_out"
  fi
fi

# Step 9: final status
step "9/9" "Final status"
if mount | grep -q " ${MOUNT_POINT} "; then
  log "SUCCESS: VMware shared folders are mounted at ${MOUNT_POINT} and appear owned by UID:${UID_NUM} GID:${GID_NUM}."
  ls -al -- "${MOUNT_POINT}" || true
  exit 0
else
  log "WARNING: Mount not active. Please check that Shared Folders are enabled in VMware Workstation for this VM and that at least one share exists."
  log "Inspect service logs: systemctl status vmhgfs-mount.service"
  log "View recent vmhgfs-fuse diagnostic output above."
  exit 5
fi