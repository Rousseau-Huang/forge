#pragma once

#include <libvirt/libvirt.h>

virDomainPtr define_domain(virConnectPtr conn, const char* xml);