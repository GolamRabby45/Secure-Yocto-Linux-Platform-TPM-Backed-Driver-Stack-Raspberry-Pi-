#!/usr/bin/env bash
set -euo pipefail

DEV="${1:-/dev/secureio0}"

if [[ ! -e "${DEV}" ]]; then
  echo "${DEV} not found. Is secureio_driver loaded?" >&2
  exit 1
fi

secureioctl "${DEV}" cfg i2c 1 0x68
secureioctl "${DEV}" read 0x75 1
