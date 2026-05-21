SUMMARY = "U-Boot boot script with measured-boot hooks"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

DEPENDS = "u-boot-tools-native"

SRC_URI = "file://boot.cmd"

S = "${WORKDIR}"

do_compile() {
    ${STAGING_BINDIR_NATIVE}/mkimage -A arm64 -T script -C none -n "secure-edge-boot" \
        -d ${WORKDIR}/boot.cmd ${WORKDIR}/boot.scr
}

do_install() {
    install -d ${D}/boot
    install -m 0644 ${WORKDIR}/boot.scr ${D}/boot/boot.scr
    install -m 0644 ${WORKDIR}/boot.cmd ${D}/boot/boot.cmd
}

FILES:${PN} += "/boot/boot.scr /boot/boot.cmd"
