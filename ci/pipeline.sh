#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "[ci] validate layer"
"${ROOT_DIR}/scripts/validate-layer.sh"

echo "[ci] optional cross-toolchain smoke"
"${ROOT_DIR}/scripts/toolchain-smoke.sh"

echo "[ci] userspace build + unit test"
cmake -S "${ROOT_DIR}/app" -B "${ROOT_DIR}/build-app" -G Ninja
cmake --build "${ROOT_DIR}/build-app"
ctest --test-dir "${ROOT_DIR}/build-app" --output-on-failure

echo "[ci] yocto metadata dry run"
"${ROOT_DIR}/scripts/build-image.sh" --dry-run

echo "[ci] complete"
