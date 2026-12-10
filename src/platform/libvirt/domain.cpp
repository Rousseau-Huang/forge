#include "forge/platform/libvirt/domain.hpp"

virDomainPtr define_domain(virConnectPtr conn, const char* xml){
    return virDomainDefineXML(conn, xml);
}

int start_domain(virDomainPtr domain){
    return virDomainCreate(domain);
}

int stop_domain(virDomainPtr domain){
    return virDomainDestroy(domain);
}

int shutdown_domain(virDomainPtr domain){
    return virDomainShutdown(domain);
}

int get_domain_state(virDomainPtr domain, int* state){
    int reason;
    return virDomainGetState(domain,state,&reason,0);
}