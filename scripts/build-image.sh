#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
YOCTO_DIR="${ROOT_DIR}/yocto"
KAS_FILE="${YOCTO_DIR}/kas-secure-rpi.yml"

if [[ "${1:-}" == "--dry-run" ]]; then
  echo "[build-image] Dry run"
  test -f "${KAS_FILE}"
  test -d "${YOCTO_DIR}/meta-secureedge"
  echo "[build-image] OK: metadata present"
  exit 0
fi

if ! command -v kas >/dev/null 2>&1; then
  echo "kas not found; run inside docker image or install kas" >&2
  exit 1
fi

cd "${YOCTO_DIR}"
kas build "${KAS_FILE}"
