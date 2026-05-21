SUMMARY = "Secure sensor char driver with I2C/SPI backends"
DESCRIPTION = "Out-of-tree Linux kernel module exposing /dev/secureio0 for sensor register access"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit module

SRC_URI = " \
    file://Makefile \
    file://secureio_driver.c \
    file://secureio_uapi.h \
"

S = "${WORKDIR}"

EXTRA_OEMAKE += "KERNEL_SRC=${STAGING_KERNEL_DIR}"

RPROVIDES:${PN} += "kernel-module-secureio-driver"
KERNEL_MODULE_AUTOLOAD += "secureio_driver"

FILES:${PN} += "${includedir}/secureio_uapi.h"

do_install:append() {
    install -d ${D}${includedir}
    install -m 0644 ${S}/secureio_uapi.h ${D}${includedir}/secureio_uapi.h
}
