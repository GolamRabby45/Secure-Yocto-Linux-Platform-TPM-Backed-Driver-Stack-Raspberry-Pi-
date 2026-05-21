#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
LAYER_DIR="${ROOT_DIR}/yocto/meta-secureedge"

required_files=(
  "${LAYER_DIR}/conf/layer.conf"
  "${LAYER_DIR}/recipes-core/images/secure-edge-image.bb"
  "${LAYER_DIR}/recipes-core/packagegroups/packagegroup-secure-edge.bb"
  "${LAYER_DIR}/recipes-kernel/secureio-driver/secureio-driver_1.0.bb"
  "${LAYER_DIR}/recipes-apps/secureio-tools/secureio-tools_1.0.bb"
  "${LAYER_DIR}/recipes-security/tpm-init/tpm-init_1.0.bb"
)

for f in "${required_files[@]}"; do
  if [[ ! -f "${f}" ]]; then
    echo "missing: ${f}" >&2
    exit 1
  fi
done

echo "[validate-layer] required Yocto metadata exists"
