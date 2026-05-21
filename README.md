# Secure Yocto Linux Platform & TPM-Backed Driver Stack (Raspberry Pi)

This repository is a complete reference implementation of a production-style embedded Linux stack for Raspberry Pi:

- Custom Yocto image with a dedicated meta-layer (`meta-secureedge`)
- Linux character device driver for sensor I/O (`SPI`/`I2C`) exposed as `/dev/secureio0`
- Secure boot support hooks (`U-Boot` boot script + TPM2 measured-boot initialization)
- Reproducible Docker build environment
- CI pipeline for linting, compile checks, userspace unit tests, and smoke tests

## Architecture at a glance

- **Kernel space**: `secureio_driver` character driver
- **User space**: `secureioctl` C CLI and C++ sample ingestion app
- **Security**: TPM2 startup, PCR extension, sealed-key workflow template
- **Build system**: Yocto (`bitbake`), custom recipes, Dockerized toolchain
- **Automation**: CI script and GitHub Actions workflow

## Repository layout

- `yocto/meta-secureedge/` - custom Yocto layer and recipes
- `app/` - host-side mirror of user-space app/test code
- `docker/` - deterministic build container
- `scripts/` - helper scripts for build, test, and TPM checks
- `docs/` - architecture, security model, V-model traceability
- `ci/` - local CI entrypoint used by GitHub Actions

## Quick start

### 1) Build inside Docker

```bash
cd secure-yocto-tpm-rpi
docker build -t secureedge-yocto -f docker/Dockerfile .
docker run --rm -it -v "$PWD":/workspace secureedge-yocto /workspace/scripts/build-image.sh
```

### 2) Build userspace tools locally

```bash
cmake -S app -B build-app
cmake --build build-app
ctest --test-dir build-app
```

### 3) Run CI checks locally

```bash
./ci/pipeline.sh
```

### 4) On-target smoke checks

```bash
# run on target after flashing the image
ls -l /dev/secureio0
secureioctl /dev/secureio0 cfg i2c 1 0x68
secureioctl /dev/secureio0 read 0x75 1
systemctl status tpm-init.service
./scripts/ethernet-smoke.sh eth0
```

## Yocto image target

- Image recipe: `secure-edge-image`
- Main packagegroup: `packagegroup-secure-edge`
- Layer: `meta-secureedge`

## Security notes

This project includes measured-boot scaffolding and TPM2 workflows meant for development and integration. For production:

- enforce signed U-Boot and kernel artifacts
- lock boot configuration and disable insecure fallbacks
- protect key material with board-specific provisioning

## License

MIT (see `LICENSE`).
