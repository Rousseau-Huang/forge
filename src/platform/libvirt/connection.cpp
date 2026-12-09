#include <iostream>
#include <libvirt/libvirt.h>

int main() {
  virConnectPtr conn = virConnectOpen("qemu:///system");
  if (conn == nullptr) {
    std::cerr << "Failed to connect to libvirt" << std::endl;
    return 1;
  }
  //   virDomainPtr *domains = nullptr;
  //   int num_domains = virConnectListAllDomains(
  //       conn, &domains, VIR_CONNECT_LIST_DOMAINS_PERSISTENT);
  //   if (num_domains < 0) {
  //     std::cerr << "Failed to list domains!" << std::endl;
  //     virConnectClose(conn);
  //     return 1;
  //   }
  //   std::cout << "Active domains: " << num_domains << std::endl;
  //   for (int i = 0; i < num_domains; i++) {
  //     std::cout << virDomainGetName(domains[i]) << std::endl;
  //     virDomainFree(domains[i]);
  //   }
  //   free(domains);
  // std::cout<<"Connected to libvirt successfully!"<<std::endl;
  // unsigned long hypervisor_version;
  // std::cout<<virConnectGetVersion(conn, &hypervisor_version)<<std::endl;
  // std::cout<<"Hypervisor Version: "<<hypervisor_version<<std::endl;

  const char *xml = R"xml(
    <domain type='qemu'>
        <name>forge-xml-test</name>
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

  virDomainPtr domain = virDomainDefineXML(conn, xml);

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