#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="${ROOT_DIR}/build-app/secureioctl"

if [[ ! -x "${BIN}" ]]; then
  echo "binary not found, run: make app-build" >&2
  exit 1
fi

gdb -q "${BIN}" \
  -ex "set pagination off" \
  -ex "set args /dev/secureio0 read 0x75 1" \
  -ex "run"
