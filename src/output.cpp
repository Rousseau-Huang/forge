#include "forge/output.hpp"
#include <cstring>
#include <iostream>

void output_forge() {
  std::cout << "forge is a VM manager for managing Multipass virtual machines."
            << std::endl;
}

void output_version() { std::cout << "v0.0.1" << std::endl; }

void output_help() {
  std::cout << "Usage: forge [option]" << std::endl;
  std::cout << "Options:" << std::endl;
  std::cout << "--help\t\tDisplay help information." << std::endl;
  std::cout << "--version\tDisplay forge version." << std::endl;
}

void output_error(int error_code) {
  if (error_code == 401) {
    std::cerr<<"Error: can not found instance."<<std::endl;
  } else if (error_code == 404) {
    std::cerr << "Error: commands not found." << std::endl;
  } else if (error_code == 409) {
    std::cerr << "Error: commands is conflict. Please check carefully: "
              << std::endl;
    std::cerr << "forge [command] [--options]" << std::endl;
  } else if (error_code == 410) {
    std::cerr << "Error: instance is conflict. Please launch one of instances."
              << std::endl;
  }
}