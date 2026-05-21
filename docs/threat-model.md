# Threat Model (Summary)

## Assets

- Boot integrity (U-Boot, kernel, DTB)
- Sensor data integrity
- Device identity and sealed secrets

## Threats

- Unauthorized boot artifact replacement
- Sensor bus tampering or unsafe runtime reconfiguration
- Key exfiltration from unsealed storage

## Mitigations in this project

- U-Boot measured-boot hooks (scriptable extension path)
- TPM2 PCR extension and optional sealed-key workflow
- Driver-level locking and bounded transfer lengths
- Reproducible builds + CI checks to reduce drift

## Production hardening next steps

- Signed FIT image verification in U-Boot
- Secure provisioning flow and anti-rollback
- SELinux/AppArmor policy for userspace driver clients
