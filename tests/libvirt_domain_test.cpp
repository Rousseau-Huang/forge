#include "forge/platform/libvirt/connection.hpp"
#include "forge/platform/libvirt/domain.hpp"
#include <iostream>

int main() {
  virConnectPtr conn =
      connect_libvirt(); // get the virtual connection pointer that name conn
  const char *xml = R"xml(
        <domain type='qemu'>
            <name>virtual-instance-test-1</name>
            <memory unit='MiB'>2048</memory>
            <vcpu>2</vcpu>

            <os>
                <type arch='x86_64'>hvm</type>
            </os>

            <devices>
                <emulator>/usr/bin/qemu-system-x86_64</emulator>
                <disk type='file' device='disk'>
                    <driver name='qemu' type='qcow2'/>
                    <source file='/var/lib/libvirt/images/forge-ubuntu.qcow2'/>
                    <target dev='vda' bus='virtio'/>
                </disk>
            </devices>
        </domain>
    )xml";

  if (conn == nullptr) {
    std::cerr << "Failed to connect to libvirt!" << std::endl;
    return 1;
  }
  virDomainPtr domain = define_domain(conn, xml);

  if (domain == nullptr) {
    std::cerr << "Failed to define domain!" << std::endl;
    virConnectClose(conn);
    return 1;
  }

  std::cout << "Domain defined:" << virDomainGetName(domain) << std::endl;

  virDomainFree(domain);
  virConnectClose(conn);

  return 0;
}