# Forge Libvirt Ubuntu Guest Integration Test

## 1. Overview

This document records the integration test of Forge's Libvirt and QEMU backend.

The objective is to verify that Forge can define and start a real Ubuntu virtual machine through libvirt, with a system disk, cloud-init configuration, virtual network interface, and SSH access.

## 2. Test Environment

| Component | Version / Configuration |
|---|---|
| Hypervisor | QEMU |
| QEMU Version | 8.2.2 |
| Libvirt | 10.0.0 |
| Libvirt Connection | `qemu:///system` |
| Virtualization Mode | QEMU TCG |
| Guest OS | Ubuntu 26.04.1 LTS |
| Guest Name | `virtual-instance-test-1` |
| Guest Hostname | `forge-instance-001` |
| Network | libvirt default NAT |
| Network Model | VirtIO |

## 3. Guest Resources

The following resources were prepared manually for this integration test.

| Resource | Location |
|---|---|
| Ubuntu Cloud Image | `~/Downloads/forge-images/ubuntu-26.04/` |
| Instance Disk | `/var/lib/libvirt/images/forge/virtual-instance-test-1.qcow2` |
| Cloud-init Seed ISO | `/var/lib/libvirt/images/forge/seed.iso` |

The Seed ISO contains:

- `user-data`: Creates the `forge` user and injects its SSH public key.
- `meta-data`: Defines the instance ID and hostname.

Cloud-init uses the NoCloud datasource.

## 4. Domain Configuration

The Domain XML includes the following devices:

### System Disk

- Disk format: QCOW2
- Target device: `vda`
- Bus: VirtIO

### Cloud-init Seed

- Device type: CD-ROM
- Image format: RAW
- Target device: `sda`
- Bus: SATA
- Read-only: Enabled

### Serial Console

- Serial device: PTY
- Console device: PTY
- Enables access through `virsh console`.

### Network Interface

- Interface type: Network
- Source network: `default`
- Network model: VirtIO

## 5. Build and Define Domain

Run from the Forge project root directory on the Multipass VM `tutorial`:

```bash
clang++ tests/libvirt_domain_test.cpp \
  src/platform/libvirt/connection.cpp \
  src/platform/libvirt/domain.cpp \
  -Iinclude \
  $(pkg-config --cflags --libs libvirt) \
  -o tests/exec/libvirt_domain_test
```

Execute the test:

```bash
./tests/exec/libvirt_domain_test
```

Verify the Domain:

```bash
virsh -c qemu:///system list --all
```

## 6. Verify Guest Lifecycle

Start the Guest and verify its state:

```bash
virsh -c qemu:///system start virtual-instance-test-1

virsh -c qemu:///system domstate virtual-instance-test-1
```

Expected state:

```text
running
```

## 7. Verify Network Connectivity

Check the configured network interface:

```bash
virsh -c qemu:///system domiflist virtual-instance-test-1
```

Check the assigned IP address:

```bash
virsh -c qemu:///system domifaddr virtual-instance-test-1
```

Check the DHCP lease:

```bash
virsh -c qemu:///system net-dhcp-leases default
```

Verified Guest network address:

```text
192.168.122.187
```

## 8. Verify SSH Access

From the Multipass VM `tutorial`, connect to the Guest:

```bash
ssh -i ~/.ssh/id_ed25519 forge@192.168.122.187
```

Expected login prompt:

```text
forge@forge-instance-001:~$
```

SSH public-key authentication was successful.

## 9. Verify Guest Operating System

Inside the Forge Guest VM `virtual-instance-test-1`, execute:

```bash
df -h
```

The command successfully returned the Guest filesystem information.

The Guest was confirmed to be running Ubuntu 26.04.1 LTS.

## 10. Test Results

| Test Item | Result |
|---|---|
| Libvirt connection | PASS |
| Domain definition | PASS |
| QCOW2 system disk attachment | PASS |
| Cloud-init Seed ISO attachment | PASS |
| Serial console configuration | PASS |
| VirtIO network configuration | PASS |
| Guest startup | PASS |
| DHCP address assignment | PASS |
| Cloud-init user creation | PASS |
| SSH public-key authentication | PASS |
| Guest filesystem access | PASS |

## 11. Limitations

This integration test currently relies on manually prepared resources and a predefined Domain XML.

The following capabilities have not yet been integrated into the Forge application workflow:

- Automatic Ubuntu image download and management.
- Automatic instance disk provisioning.
- Automatic cloud-init configuration generation.
- Automatic Seed ISO generation.
- Complete orchestration through the `forge launch` command.

These capabilities are planned for subsequent development.

## 12. Conclusion

Forge has successfully created and started a real Ubuntu Guest through the libvirt and QEMU backend.

The Guest completed cloud-init initialization, obtained an IP address through libvirt's default NAT network, and accepted SSH connections using public-key authentication.

This integration test establishes a working baseline for the future implementation of Forge's Image Manager and Instance Manager.