#include "forge/platform/libvirt/connection.hpp"
#include "forge/platform/libvirt/domain.hpp"
#include <iostream>

int main() {
  virConnectPtr conn = connect_libvirt();
  if (conn == nullptr) {
    return 1;
  }
  virDomainPtr domain = virDomainLookupByName(conn, "virtual-instance-test-1");
  if (domain == nullptr) {
    virConnectClose(conn);
    return 1;
  }
  std::cout << "========== Forge Domain Lifecycle Test ==========" << std::endl;
  std::cout << "1. Show Domain State\n"
            << "2. Start Domain\n"
            << "3. Shutdown Domain\n"
            << "4. Destroy Domain\n"
            << "0. Exit" << std::endl;
  std::cout << "Please select an operation:" << std::endl;
  int choice;
  int state;
  bool running = true;
  while (running) {
    std::cin >> choice;
    switch (choice) {
    case 0: {
      std::cout << "user exit for safety." << std::endl;
      running = false;
      break;
    }
    case 1: {
      int result = get_domain_state(domain, &state);
      if (result == 0) {
        if (state == VIR_DOMAIN_RUNNING) {
          std::cout << "Domain State: running" << std::endl;
        } else if (state == VIR_DOMAIN_SHUTOFF) {
          std::cout << "Domain State: shut off" << std::endl;
        } else if (state == VIR_DOMAIN_PAUSED) {
          std::cout << "Domain State: paused" << std::endl;
        } else {
          std::cout << "Domain State: " << state << std::endl;
        }
      } else {
        std::cerr << "Failed to get domain state." << std::endl;
      }
      break;
    }
    case 2: {
      std::cout << "Domain Start Status:" << start_domain(domain) << std::endl;
      break;
    }
    case 3: {
      std::cout << "Domain Shutdown Status:" << shutdown_domain(domain)
                << std::endl;
      break;
    }
    case 4: {
      std::cout << "Domain Destroy Status:" << stop_domain(domain) << std::endl;
      break;
    }
    default:
      std::cout << "Invalid operation." << std::endl;
      break;
    }
  }
  virDomainFree(domain);
  virConnectClose(conn);
  return 0;
}