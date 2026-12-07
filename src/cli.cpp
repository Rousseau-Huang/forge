#include <cstring>
#include <iostream>

#include "forge/cli.hpp"
#include "forge/commands.hpp"
#include "forge/output.hpp"

// defined a enum class have four status: None, Help, Version, Launch.
enum class Operation { None, Version, Help, Launch };

int run_cli(int argc, char *argv[]) {
  Operation current_operation = Operation::None;
  const char *instance_name = nullptr;
  int instance_provided = 0; // if this flag equal 1, that mean instance join in it,
                         // so the next instance will miss.
  for (int i = 1; i < argc; i++) {
    if (current_operation == Operation::None) {
      if (std::strcmp(argv[i], "--version") == 0) {
        current_operation = Operation::Version;
      } else if (std::strcmp(argv[i], "--help") == 0) {
        current_operation = Operation::Help;
      } else if (std::strcmp(argv[i], "launch") == 0) {
        current_operation = Operation::Launch;
      } else {
        output_error(404);
        return 1; // Error statu code 1, exit.
      }
    } else if (current_operation == Operation::Launch) {
      if (std::strncmp(argv[i], "--", 2) == 0) {
        output_error(409);
        return 1; // Error statu code 1, exit.
      } else {
        if (instance_provided == 0) {
          instance_name = argv[i];
          instance_provided = 1;
        } else {
          output_error(410);
          return 1;
        }
      }
    } else {
      output_error(409);
      return 1; // Error statu code 1, exit.
    }
  }
  if (current_operation == Operation::None) {
    output_forge();
  } else if (current_operation == Operation::Version) {
    output_version();
  } else if (current_operation == Operation::Help) {
    output_help();
  } else if (current_operation == Operation::Launch) {
    if (instance_provided == 0) {
      output_error(401);
      return 1;
    } else {
      launch(instance_name);
    }
  }
  return 0;
}