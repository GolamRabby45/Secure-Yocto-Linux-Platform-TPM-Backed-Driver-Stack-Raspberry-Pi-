SUMMARY = "TPM2 measured-boot initialization"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit systemd

SRC_URI = " \
    file://tpm-init.sh \
    file://tpm-init.service \
"

S = "${WORKDIR}"

RDEPENDS:${PN} += "bash tpm2-tools coreutils"

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "tpm-init.service"

FILES:${PN} += "${systemd_system_unitdir}/tpm-init.service ${sbindir}/tpm-init.sh"

do_install() {
    install -d ${D}${sbindir}
    install -m 0755 ${WORKDIR}/tpm-init.sh ${D}${sbindir}/tpm-init.sh

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/tpm-init.service ${D}${systemd_system_unitdir}/tpm-init.service
}
