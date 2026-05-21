# Architecture

## Data flow

1. Sensor register access happens through kernel `secureio_driver` via `I2C` or `SPI`.
2. Driver exposes a stable ABI through `/dev/secureio0` and IOCTL commands.
3. User-space tools (`secureioctl`, `sensor_ingest`) configure the bus and pull frames.
4. Telemetry is logged via UART/network services from user space.

## Components

- **Yocto image (`secure-edge-image`)**
  - includes kernel module, tools, TPM2 stack, diagnostics
- **Kernel module (`secureio_driver`)**
  - char device registration
  - SPI/I2C transfer path
  - thread-safe per-device state
- **User-space tools**
  - register read/write
  - scripted sampling
  - parser/unit tests
- **Security**
  - TPM2 init service
  - PCR measurements for boot artifacts

## Deployment profile

- Target: Raspberry Pi family (Yocto + `meta-raspberrypi`)
- Build host: Linux container with deterministic toolchain
- CI: lint + compile + unit test + static checks
