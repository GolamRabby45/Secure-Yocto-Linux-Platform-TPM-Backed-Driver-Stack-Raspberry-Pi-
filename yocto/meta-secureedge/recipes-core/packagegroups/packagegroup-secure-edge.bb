SUMMARY = "Secure edge runtime package group"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit packagegroup

RDEPENDS:${PN} = " \
    kernel-modules \
    secureio-driver \
    secureio-tools \
    tpm2-tools \
    tpm2-tss \
    tpm-init \
    rpi-u-boot-scr \
    rpi-config \
    i2c-tools \
    spi-tools \
    iproute2 \
    ethtool \
    openssh \
"
