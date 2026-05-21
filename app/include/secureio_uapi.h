#ifndef SECUREIO_UAPI_H_
#define SECUREIO_UAPI_H_

#if defined(__linux__)
#include <linux/ioctl.h>
#include <linux/types.h>
#else
#include <sys/ioctl.h>
#include <stdint.h>
typedef uint8_t __u8;
typedef uint16_t __u16;
#endif

#define SECUREIO_IOC_MAGIC 'S'

#define SECUREIO_BUS_I2C 1
#define SECUREIO_BUS_SPI 2

struct secureio_config {
    __u8 bus_type;
    __u8 bus_id;
    __u8 chip_select;
    __u8 reserved0;
    __u16 i2c_addr;
    __u16 max_transfer;
};

struct secureio_xfer {
    __u16 reg;
    __u16 len;
    __u8 data[256];
};

#define SECUREIO_IOC_SET_CONFIG _IOW(SECUREIO_IOC_MAGIC, 0x01, struct secureio_config)
#define SECUREIO_IOC_READ_REG   _IOWR(SECUREIO_IOC_MAGIC, 0x02, struct secureio_xfer)
#define SECUREIO_IOC_WRITE_REG  _IOW(SECUREIO_IOC_MAGIC, 0x03, struct secureio_xfer)

#endif
