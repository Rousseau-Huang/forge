#include "forge/platform/libvirt/domain.hpp"

virDomainPtr define_domain(virConnectPtr conn, const char* xml){
    return virDomainDefineXML(conn, xml);
}