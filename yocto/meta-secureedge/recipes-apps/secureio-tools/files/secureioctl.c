#include "secureio_common.h"
#include "secureio_uapi.h"

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

static void usage(const char* prog)
{
    fprintf(stderr,
            "Usage:\n"
            "  %s <dev> cfg <i2c|spi> <bus_id> <addr_or_cs>\n"
            "  %s <dev> read <reg_hex> <len>\n"
            "  %s <dev> write <reg_hex> <aa,bb,cc>\n",
            prog, prog, prog);
}

int main(int argc, char** argv)
{
    if (argc < 4) {
        usage(argv[0]);
        return 2;
    }

    const char* dev = argv[1];
    const char* cmd = argv[2];

    int fd = open(dev, O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    int rc = 0;

    if (strcmp(cmd, "cfg") == 0) {
        if (argc != 6) {
            usage(argv[0]);
            rc = 2;
            goto out;
        }

        struct secureio_config cfg = {0};
        cfg.bus_id = (uint8_t)strtoul(argv[4], NULL, 0);
        cfg.max_transfer = 256;

        if (strcmp(argv[3], "i2c") == 0) {
            cfg.bus_type = SECUREIO_BUS_I2C;
            cfg.i2c_addr = (uint16_t)strtoul(argv[5], NULL, 0);
        } else if (strcmp(argv[3], "spi") == 0) {
            cfg.bus_type = SECUREIO_BUS_SPI;
            cfg.chip_select = (uint8_t)strtoul(argv[5], NULL, 0);
        } else {
            fprintf(stderr, "invalid bus type: %s\n", argv[3]);
            rc = 2;
            goto out;
        }

        if (ioctl(fd, SECUREIO_IOC_SET_CONFIG, &cfg) < 0) {
            perror("ioctl(SET_CONFIG)");
            rc = 1;
            goto out;
        }

        printf("config applied\n");
    } else if (strcmp(cmd, "read") == 0) {
        if (argc != 5) {
            usage(argv[0]);
            rc = 2;
            goto out;
        }

        struct secureio_xfer xfer = {0};
        xfer.reg = (uint16_t)strtoul(argv[3], NULL, 16);
        xfer.len = (uint16_t)strtoul(argv[4], NULL, 0);

        if (xfer.len == 0 || xfer.len > sizeof(xfer.data)) {
            fprintf(stderr, "invalid read length\n");
            rc = 2;
            goto out;
        }

        if (ioctl(fd, SECUREIO_IOC_READ_REG, &xfer) < 0) {
            perror("ioctl(READ_REG)");
            rc = 1;
            goto out;
        }

        for (uint16_t i = 0; i < xfer.len; ++i) {
            printf("%02x", xfer.data[i]);
            if (i + 1 < xfer.len) {
                putchar(' ');
            }
        }
        putchar('\n');
    } else if (strcmp(cmd, "write") == 0) {
        if (argc != 5) {
            usage(argv[0]);
            rc = 2;
            goto out;
        }

        struct secureio_xfer xfer = {0};
        xfer.reg = (uint16_t)strtoul(argv[3], NULL, 16);

        size_t parsed = 0;
        int prc = secureio_parse_hex_bytes(argv[4], xfer.data, sizeof(xfer.data), &parsed);
        if (prc != 0) {
            fprintf(stderr, "invalid data list\n");
            rc = 2;
            goto out;
        }

        xfer.len = (uint16_t)parsed;

        if (ioctl(fd, SECUREIO_IOC_WRITE_REG, &xfer) < 0) {
            perror("ioctl(WRITE_REG)");
            rc = 1;
            goto out;
        }

        printf("write ok (%u bytes)\n", xfer.len);
    } else {
        usage(argv[0]);
        rc = 2;
    }

out:
    close(fd);
    return rc;
}
