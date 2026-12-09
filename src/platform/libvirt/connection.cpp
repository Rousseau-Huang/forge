#include "forge/platform/libvirt/connection.hpp"
#include <iostream>

virConnectPtr connect_libvirt() {

  virConnectPtr conn = virConnectOpen("qemu:///system");

  if (conn == nullptr) {
    std::cerr<<"Failed to connect to libvirt"<<std::endl;
    return nullptr;
  }

  return conn;
}
