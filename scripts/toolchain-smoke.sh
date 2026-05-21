#!/usr/bin/env bash
set -euo pipefail

if command -v arm-none-eabi-gcc >/dev/null 2>&1; then
  arm-none-eabi-gcc --version | head -n1
else
  echo "arm-none-eabi-gcc not installed (optional in host CI)"
fi

if command -v arm-none-eabi-gdb >/dev/null 2>&1; then
  arm-none-eabi-gdb --version | head -n1
else
  echo "arm-none-eabi-gdb not installed (optional in host CI)"
fi
