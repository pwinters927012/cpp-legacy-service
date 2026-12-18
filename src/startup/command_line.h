#ifndef SRC_STARTUP_COMMAND_LINE_H_
#define SRC_STARTUP_COMMAND_LINE_H_

#include <string>

#include "interfaces/logger.h"

// The options you can pass to regservice. Run "regservice --help" to see them.
struct CommandLine {
  std::string data_dir;  // "" means the folder CMake baked in.
  int port = 0;          // 0 means config.csv, else 8080.
  std::string scenario;  // "" means no scenario.
  bool replay = false;
  LogLevel log_level = LogLevel::kInfo;
  bool doctor = false;
  bool version = false;
  bool help = false;
};

// Reads argv into options. On a problem, returns false and puts a sentence
// for the user in error.
bool ParseCommandLine(int argc, const char* const argv[], CommandLine& options,
                      std::string& error);

// The text "regservice --help" prints.
std::string CommandLineHelp();

#endif  // SRC_STARTUP_COMMAND_LINE_H_
