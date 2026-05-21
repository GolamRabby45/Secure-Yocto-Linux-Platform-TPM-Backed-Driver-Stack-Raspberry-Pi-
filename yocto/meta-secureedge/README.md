# meta-secureedge

Custom Yocto layer for Raspberry Pi secure edge platform.

## Recipes

- `secure-edge-image`: custom image
- `packagegroup-secure-edge`: package bundle
- `secureio-driver`: kernel char driver (`/dev/secureio0`)
- `secureio-tools`: CLI + ingestion utilities
- `tpm-init`: TPM2 measured-boot startup service
- `rpi-u-boot-scr`: measured boot U-Boot script
- `rpi-config`: Raspberry Pi boot/module defaults
