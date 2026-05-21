#!/usr/bin/env bash
set -euo pipefail

if ! command -v tpm2_pcrread >/dev/null 2>&1; then
  echo "tpm2-tools not found" >&2
  exit 1
fi

echo "[tpm-check] PCR 8/9/10 values"
tpm2_pcrread sha256:8,9,10
