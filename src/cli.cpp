#include <iostream>
#include <cstring>
#include "forge/cli.hpp"

int run_cli(int argc, char* argv[]){
    if(argc == 1){
        std::cout<<"Forge is a VM manager for managing Multipass virtual machines."<<std::endl;
    }
    else if(argc > 1){
        if(std::strcmp(argv[1],"--help")==0){
            std::cout<<"Usage: forge [option]\n"<<std::endl;
            std::cout<<"Options:"<<std::endl;
            std::cout<<"\t--help\t\tDisplay help information."<<std::endl;
            std::cout<<"\t--version\t\tDisplay forge version."<<std::endl;
        }
        else if(std::strcmp(argv[1],"--version")==0){
            std::cout<<"forge version: v0.0.1"<<std::endl;
        }
        else{
            std::cerr<<"Error: Unknown command '"<<argv[1]<<"'"<<std::endl;
            return 1;
        }
    }
    return 0;
}