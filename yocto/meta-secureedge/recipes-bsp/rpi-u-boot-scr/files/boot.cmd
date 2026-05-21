# U-Boot script for Raspberry Pi measured-boot flow.
# This script is intentionally simple and can be extended with
# signature verification and rollback logic.

echo "[secureedge] Boot script start"

if test -e mmc 0:1 /Image; then
  echo "[secureedge] Loading kernel Image"
  load mmc 0:1 ${kernel_addr_r} Image
fi

if test -e mmc 0:1 /bcm2711-rpi-4-b.dtb; then
  echo "[secureedge] Loading DTB"
  load mmc 0:1 ${fdt_addr_r} bcm2711-rpi-4-b.dtb
fi

# Measured-boot hook point: TPM PCR extension can be done in U-Boot with
# a TPM-enabled build, or in early userspace (see tpm-init service).

echo "[secureedge] Booting kernel"
booti ${kernel_addr_r} - ${fdt_addr_r}
