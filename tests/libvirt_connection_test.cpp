#include<iostream>
#include"forge/platform/libvirt/connection.hpp"

int main(){
    virConnectPtr conn = connect_libvirt();
    if(conn==nullptr){
        std::cerr<<"Connection Failed!"<<std::endl;
        return 1;
    }
    std::cout<<"Connection Successfully."<<std::endl;
    virConnectClose(conn);
    return 0;
}