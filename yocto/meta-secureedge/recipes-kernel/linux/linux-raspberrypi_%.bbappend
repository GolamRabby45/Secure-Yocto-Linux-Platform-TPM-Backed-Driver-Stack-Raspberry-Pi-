FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " file://tpm-security.cfg"

KERNEL_CONFIG_FRAGMENTS:append = " tpm-security.cfg"
