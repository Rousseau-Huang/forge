#pragma once

#include <libvirt/libvirt.h>

virDomainPtr define_domain(virConnectPtr conn, const char* xml);

int start_domain(virDomainPtr domain);

int stop_domain(virDomainPtr domain); // force

int shutdown_domain(virDomainPtr domain); // no force

int get_domain_state(virDomainPtr domain, int* state);