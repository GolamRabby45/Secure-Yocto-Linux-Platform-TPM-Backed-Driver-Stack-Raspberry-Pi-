SUMMARY = "Secure edge Raspberry Pi image with TPM-backed measurement and sensor driver"
LICENSE = "MIT"

inherit core-image

IMAGE_FEATURES += "package-management"

IMAGE_INSTALL += " \
    packagegroup-secure-edge \
"
