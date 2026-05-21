SUMMARY = "Raspberry Pi boot and module defaults for secure edge stack"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://config.txt"

S = "${WORKDIR}"

do_install() {
    install -d ${D}/boot
    install -m 0644 ${WORKDIR}/config.txt ${D}/boot/config.txt

    install -d ${D}${sysconfdir}/modules-load.d
    printf "secureio_driver\n" > ${D}${sysconfdir}/modules-load.d/secureio.conf
}

FILES:${PN} += "/boot/config.txt ${sysconfdir}/modules-load.d/secureio.conf"
