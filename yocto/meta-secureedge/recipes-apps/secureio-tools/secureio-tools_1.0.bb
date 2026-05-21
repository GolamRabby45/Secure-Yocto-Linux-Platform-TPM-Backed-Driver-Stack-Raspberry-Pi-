SUMMARY = "User-space tools for secureio char driver"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit cmake

SRC_URI = " \
    file://CMakeLists.txt \
    file://secureioctl.c \
    file://sensor_ingest.cpp \
    file://telemetry_bridge.cpp \
    file://secureio_common.c \
    file://include/secureio_common.h \
    file://include/secureio_uapi.h \
"

S = "${WORKDIR}"

FILES:${PN} += "${bindir}/secureioctl ${bindir}/sensor_ingest ${bindir}/telemetry_bridge"
