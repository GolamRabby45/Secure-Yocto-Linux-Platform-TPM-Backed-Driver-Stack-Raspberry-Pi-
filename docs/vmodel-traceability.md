# V-Model Traceability (Lightweight)

| Requirement | Design/Implementation | Verification |
|---|---|---|
| Driver must expose sensor register I/O | `secureio_driver.c` IOCTL ABI | `secureioctl` smoke tests |
| Build must be reproducible | Docker image + Yocto recipe pinning | CI container build |
| Boot integrity evidence required | TPM2 init + PCR extension script | `scripts/tpm-measurement-check.sh` |
| MCU/sensor data path validation | userspace ingestion app | unit test + on-target test script |

This mapping can be extended into formal acceptance test documentation for audits.
