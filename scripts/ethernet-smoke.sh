#!/usr/bin/env bash
set -euo pipefail

IFACE="${1:-eth0}"

ip link show "${IFACE}"
ip addr show "${IFACE}"
ping -c 2 8.8.8.8
