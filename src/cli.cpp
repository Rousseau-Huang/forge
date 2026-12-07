#include <cstring>
#include <iostream>

#include "forge/cli.hpp"
#include "forge/commands.hpp"

// defined a enum class have four status: None, Help, Version, Launch.
enum class Operation { None, Version, Help, Launch };

int run_cli(int argc, char *argv[]) {
  Operation current_operation = Operation::None;
  for (int i = 1; i < argc; i++) {
    if (current_operation == Operation::None) {
      if (std::strcmp(argv[i], "--version") == 0) {
        current_operation = Operation::Version;
      } else if (std::strcmp(argv[i], "--help") == 0) {
        current_operation = Operation::Help;
      } else if (std::strcmp(argv[i], "launch") == 0) {
        current_operation = Operation::Launch;
      } else {
        std::cerr << "Error: commands not found." << std::endl;
        return 1; // Error statu code 1, exit.
      }
    } else {
      std::cerr << "Error: commands is conflict. Please check carefully: "
                << std::endl;
      std::cerr << "forge [command] [--options]" << std::endl;
      return 1; // Error statu code 1, exit.
    }
  }
  if (current_operation == Operation::None) {
    std::cout
        << "forge is a VM manager for managing Multipass virtual machines."
        << std::endl;
  } else if (current_operation == Operation::Version) {
    std::cout << "v0.0.1" << std::endl;
  } else if (current_operation == Operation::Help) {
    std::cout << "Usage: forge [option]" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "--help\t\tDisplay help information." << std::endl;
    std::cout << "--version\tDisplay forge version." << std::endl;
  } else if (current_operation == Operation::Launch) {
    std::cout << "forge launch VM" << std::endl;
  }
  return 0;
}