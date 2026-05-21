#include "secureio_uapi.h"

#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <chrono>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

int main(int argc, char** argv)
{
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <device> [samples]" << std::endl;
        return 2;
    }

    const std::string device = argv[1];
    const int samples = (argc > 2) ? std::stoi(argv[2]) : 32;

    int fd = open(device.c_str(), O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        std::perror("open");
        return 1;
    }

    secureio_config cfg{};
    cfg.bus_type = SECUREIO_BUS_I2C;
    cfg.bus_id = 1;
    cfg.i2c_addr = 0x68;
    cfg.max_transfer = 16;

    if (ioctl(fd, SECUREIO_IOC_SET_CONFIG, &cfg) < 0) {
        std::perror("SET_CONFIG");
        close(fd);
        return 1;
    }

    std::ofstream out("sensor_capture.csv");
    out << "sample,reg,value_hex\n";

    for (int i = 0; i < samples; ++i) {
        secureio_xfer xfer{};
        xfer.reg = 0x3B;  // example accel register base
        xfer.len = 1;

        if (ioctl(fd, SECUREIO_IOC_READ_REG, &xfer) < 0) {
            std::perror("READ_REG");
            close(fd);
            return 1;
        }

        out << i << ",0x" << std::hex << std::setw(2) << std::setfill('0')
            << xfer.reg << ",0x" << std::setw(2) << static_cast<int>(xfer.data[0]) << "\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    close(fd);
    std::cout << "Wrote sensor_capture.csv" << std::endl;
    return 0;
}
