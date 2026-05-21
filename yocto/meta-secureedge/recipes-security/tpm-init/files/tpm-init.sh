#!/bin/bash
set -euo pipefail

log() {
  echo "[tpm-init] $*"
}

if ! command -v tpm2_startup >/dev/null 2>&1; then
  log "tpm2-tools not present; skipping"
  exit 0
fi

# Safe startup sequence for measured-boot follow-up actions.
if ! tpm2_startup -c >/dev/null 2>&1; then
  log "TPM startup likely already complete, continuing"
fi

measure_file() {
  local pcr="$1"
  local file="$2"

  if [[ -f "$file" ]]; then
    local hash
    hash=$(sha256sum "$file" | awk '{print $1}')
    tpm2_pcrextend "${pcr}:sha256=${hash}"
    log "Extended PCR ${pcr} with ${file}"
  fi
}

measure_file 8 /boot/boot.scr
measure_file 9 /boot/Image
measure_file 10 /boot/bcm2711-rpi-4-b.dtb

# Optional: create a primary key as part of provisioning baseline.
if ! tpm2_getcap handles-persistent | grep -q "0x81010001"; then
  tpm2_createprimary -C o -G rsa -g sha256 -c /tmp/primary.ctx >/dev/null
  tpm2_evictcontrol -C o -c /tmp/primary.ctx 0x81010001 >/dev/null
  rm -f /tmp/primary.ctx
  log "Provisioned persistent primary key at 0x81010001"
fi

log "TPM initialization complete"
