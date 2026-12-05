#include "forge/cli.hpp"
#include <cstring>
#include <iostream>

int run_cli(int argc, char *argv[]) {
  if (argc == 1) {
    std::cout
        << "Forge is a VM manager for managing Multipass virtual machines."
        << std::endl;
  } else if (argc > 1) {
    // if(std::strcmp(argv[1],"--help")==0){
    //     std::cout<<"Usage: forge [option]\n"<<std::endl;
    //     std::cout<<"Options:"<<std::endl;
    //     std::cout<<"\t--help\t\tDisplay help information."<<std::endl;
    //     std::cout<<"\t--version\t\tDisplay forge version."<<std::endl;
    // }
    // else if(std::strcmp(argv[1],"--version")==0){
    //     std::cout<<"forge version: v0.0.1"<<std::endl;
    // }
    // else{
    //     std::cerr<<"Error: Unknown command '"<<argv[1]<<"'"<<std::endl;
    //     return 1;
    // }
    int VERSION_FLAG = 0;
    int HELP_FLAG = 0;
    for (int i = 1; i < argc; i++) {
      if (std::strcmp(argv[i], "--version") == 0) {
        // std::cout<<"argv["<<i<<"] is --version"<<std::endl;
        VERSION_FLAG = 1;
      }else if (std::strcmp(argv[i], "--help") == 0) {
        // std::cout<<"argv["<<i<<"] is --help"<<std::endl;
        HELP_FLAG = 1;
      }else{
        std::cerr<<"Error: unknown commands."<<std::endl;
        return 1;
      }
    }
    if (VERSION_FLAG == 1 && HELP_FLAG == 1) {
      std::cerr << "Error: commands can not be conflinct." << std::endl;
      return 1;
    } else if (VERSION_FLAG == 1 && HELP_FLAG == 0) {
      std::cout << "forge version: v0.0.1" << std::endl;
    } else if (VERSION_FLAG == 0 && HELP_FLAG == 1) {
        std::cout<<"Usage: forge [option]\n"<<std::endl;
        std::cout<<"Options:"<<std::endl;
        std::cout<<"--help\t\tDisplay help information."<<std::endl;
        std::cout<<"--version\tDisplay forge version."<<std::endl;
    }
  }
  return 0;
}