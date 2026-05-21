#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/i2c.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/spi/spi.h>
#include <linux/uaccess.h>

#include "secureio_uapi.h"

#define SECUREIO_DEV_NAME "secureio"

struct secureio_state {
    struct secureio_config cfg;
    struct spi_device *spi_dev;
    struct mutex lock;
};

static dev_t secureio_devt;
static struct cdev secureio_cdev;
static struct class *secureio_class;
static struct device *secureio_device;
static struct secureio_state g_secureio;

static int secureio_spi_reconfigure_locked(struct secureio_state *st)
{
    struct spi_master *master;
    struct spi_board_info info = {0};
    int rc;

    if (st->spi_dev) {
        spi_unregister_device(st->spi_dev);
        st->spi_dev = NULL;
    }

    master = spi_busnum_to_master(st->cfg.bus_id);
    if (!master) {
        return -ENODEV;
    }

    strscpy(info.modalias, "spidev", sizeof(info.modalias));
    info.max_speed_hz = 1000000;
    info.bus_num = st->cfg.bus_id;
    info.chip_select = st->cfg.chip_select;
    info.mode = SPI_MODE_0;

    st->spi_dev = spi_new_device(master, &info);
    put_device(&master->dev);

    if (!st->spi_dev) {
        return -ENODEV;
    }

    st->spi_dev->bits_per_word = 8;
    rc = spi_setup(st->spi_dev);
    if (rc < 0) {
        spi_unregister_device(st->spi_dev);
        st->spi_dev = NULL;
        return rc;
    }

    return 0;
}

static int secureio_i2c_read_locked(struct secureio_state *st, struct secureio_xfer *xfer)
{
    struct i2c_adapter *adap;
    struct i2c_msg msgs[2];
    u8 reg = (u8)(xfer->reg & 0xFF);
    int rc;

    adap = i2c_get_adapter(st->cfg.bus_id);
    if (!adap) {
        return -ENODEV;
    }

    msgs[0].addr = st->cfg.i2c_addr;
    msgs[0].flags = 0;
    msgs[0].len = 1;
    msgs[0].buf = &reg;

    msgs[1].addr = st->cfg.i2c_addr;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = xfer->len;
    msgs[1].buf = xfer->data;

    rc = i2c_transfer(adap, msgs, 2);
    i2c_put_adapter(adap);

    if (rc != 2) {
        return (rc < 0) ? rc : -EIO;
    }

    return 0;
}

static int secureio_i2c_write_locked(struct secureio_state *st, const struct secureio_xfer *xfer)
{
    struct i2c_adapter *adap;
    u8 tx[1 + sizeof(xfer->data)];
    int rc;

    adap = i2c_get_adapter(st->cfg.bus_id);
    if (!adap) {
        return -ENODEV;
    }

    tx[0] = (u8)(xfer->reg & 0xFF);
    memcpy(&tx[1], xfer->data, xfer->len);

    rc = i2c_master_send(adap, tx, xfer->len + 1);
    i2c_put_adapter(adap);

    if (rc != (int)(xfer->len + 1)) {
        return (rc < 0) ? rc : -EIO;
    }

    return 0;
}

static int secureio_spi_read_locked(struct secureio_state *st, struct secureio_xfer *xfer)
{
    struct spi_transfer tr[2] = {0};
    u8 tx_reg = (u8)(xfer->reg & 0x7F) | 0x80;

    if (!st->spi_dev) {
        return -ENODEV;
    }

    tr[0].tx_buf = &tx_reg;
    tr[0].len = 1;
    tr[1].rx_buf = xfer->data;
    tr[1].len = xfer->len;

    return spi_sync_transfer(st->spi_dev, tr, 2);
}

static int secureio_spi_write_locked(struct secureio_state *st, const struct secureio_xfer *xfer)
{
    u8 tx[1 + sizeof(xfer->data)];

    if (!st->spi_dev) {
        return -ENODEV;
    }

    tx[0] = (u8)(xfer->reg & 0x7F);
    memcpy(&tx[1], xfer->data, xfer->len);

    return spi_write(st->spi_dev, tx, xfer->len + 1);
}

static int secureio_open(struct inode *inode, struct file *file)
{
    file->private_data = &g_secureio;
    return 0;
}

static long secureio_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    struct secureio_state *st = file->private_data;
    struct secureio_config cfg;
    struct secureio_xfer xfer;
    int rc = 0;

    if (_IOC_TYPE(cmd) != SECUREIO_IOC_MAGIC) {
        return -ENOTTY;
    }

    mutex_lock(&st->lock);

    switch (cmd) {
    case SECUREIO_IOC_SET_CONFIG:
        if (copy_from_user(&cfg, (void __user *)arg, sizeof(cfg))) {
            rc = -EFAULT;
            break;
        }

        if (cfg.max_transfer == 0 || cfg.max_transfer > sizeof(xfer.data)) {
            rc = -EINVAL;
            break;
        }

        st->cfg = cfg;

        if (st->cfg.bus_type == SECUREIO_BUS_SPI) {
            rc = secureio_spi_reconfigure_locked(st);
        } else if (st->cfg.bus_type == SECUREIO_BUS_I2C) {
            if (st->spi_dev) {
                spi_unregister_device(st->spi_dev);
                st->spi_dev = NULL;
            }
        } else {
            rc = -EINVAL;
        }
        break;

    case SECUREIO_IOC_READ_REG:
        if (copy_from_user(&xfer, (void __user *)arg, sizeof(xfer))) {
            rc = -EFAULT;
            break;
        }
        if (xfer.len == 0 || xfer.len > st->cfg.max_transfer) {
            rc = -EINVAL;
            break;
        }

        if (st->cfg.bus_type == SECUREIO_BUS_I2C) {
            rc = secureio_i2c_read_locked(st, &xfer);
        } else if (st->cfg.bus_type == SECUREIO_BUS_SPI) {
            rc = secureio_spi_read_locked(st, &xfer);
        } else {
            rc = -EINVAL;
        }

        if (rc == 0 && copy_to_user((void __user *)arg, &xfer, sizeof(xfer))) {
            rc = -EFAULT;
        }
        break;

    case SECUREIO_IOC_WRITE_REG:
        if (copy_from_user(&xfer, (void __user *)arg, sizeof(xfer))) {
            rc = -EFAULT;
            break;
        }
        if (xfer.len == 0 || xfer.len > st->cfg.max_transfer) {
            rc = -EINVAL;
            break;
        }

        if (st->cfg.bus_type == SECUREIO_BUS_I2C) {
            rc = secureio_i2c_write_locked(st, &xfer);
        } else if (st->cfg.bus_type == SECUREIO_BUS_SPI) {
            rc = secureio_spi_write_locked(st, &xfer);
        } else {
            rc = -EINVAL;
        }
        break;

    default:
        rc = -ENOTTY;
        break;
    }

    mutex_unlock(&st->lock);
    return rc;
}

static const struct file_operations secureio_fops = {
    .owner = THIS_MODULE,
    .open = secureio_open,
    .unlocked_ioctl = secureio_ioctl,
#ifdef CONFIG_COMPAT
    .compat_ioctl = secureio_ioctl,
#endif
};

static int __init secureio_init(void)
{
    int rc;

    memset(&g_secureio, 0, sizeof(g_secureio));
    mutex_init(&g_secureio.lock);
    g_secureio.cfg.max_transfer = 64;

    rc = alloc_chrdev_region(&secureio_devt, 0, 1, SECUREIO_DEV_NAME);
    if (rc < 0) {
        return rc;
    }

    cdev_init(&secureio_cdev, &secureio_fops);
    secureio_cdev.owner = THIS_MODULE;

    rc = cdev_add(&secureio_cdev, secureio_devt, 1);
    if (rc < 0) {
        unregister_chrdev_region(secureio_devt, 1);
        return rc;
    }

    secureio_class = class_create(THIS_MODULE, SECUREIO_DEV_NAME);
    if (IS_ERR(secureio_class)) {
        rc = PTR_ERR(secureio_class);
        cdev_del(&secureio_cdev);
        unregister_chrdev_region(secureio_devt, 1);
        return rc;
    }

    secureio_device = device_create(secureio_class, NULL, secureio_devt, NULL, SECUREIO_DEV_NAME "0");
    if (IS_ERR(secureio_device)) {
        rc = PTR_ERR(secureio_device);
        class_destroy(secureio_class);
        cdev_del(&secureio_cdev);
        unregister_chrdev_region(secureio_devt, 1);
        return rc;
    }

    pr_info("secureio_driver: loaded (%d:%d)\n", MAJOR(secureio_devt), MINOR(secureio_devt));
    return 0;
}

static void __exit secureio_exit(void)
{
    mutex_lock(&g_secureio.lock);
    if (g_secureio.spi_dev) {
        spi_unregister_device(g_secureio.spi_dev);
        g_secureio.spi_dev = NULL;
    }
    mutex_unlock(&g_secureio.lock);

    device_destroy(secureio_class, secureio_devt);
    class_destroy(secureio_class);
    cdev_del(&secureio_cdev);
    unregister_chrdev_region(secureio_devt, 1);

    pr_info("secureio_driver: unloaded\n");
}

module_init(secureio_init);
module_exit(secureio_exit);

MODULE_DESCRIPTION("Secure sensor char driver over I2C/SPI");
MODULE_AUTHOR("Secure Edge Project");
MODULE_LICENSE("GPL");
