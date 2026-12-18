#include "startup/command_line.h"

namespace {

bool ParsePort(const std::string& text, int& port) {
  if (text.empty() || text.size() > 5) return false;
  for (char c : text) {
    if (c < '0' || c > '9') return false;
  }
  port = std::stoi(text);
  return port >= 1 && port <= 65535;
}

}  // namespace

bool ParseCommandLine(int argc, const char* const argv[], CommandLine& options,
                      std::string& error) {
  options = CommandLine();
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    const bool has_value = i + 1 < argc;
    if (arg == "--data-dir" || arg == "--port" || arg == "--scenario" ||
        arg == "--log-level") {
      if (!has_value) {
        error = arg + " needs a value after it. Run regservice --help.";
        return false;
      }
      const std::string value = argv[++i];
      if (arg == "--data-dir") {
        options.data_dir = value;
      } else if (arg == "--scenario") {
        options.scenario = value;
      } else if (arg == "--port") {
        if (!ParsePort(value, options.port)) {
          error = "--port needs a number from 1 to 65535, not '" + value + "'.";
          return false;
        }
      } else if (!ParseLogLevel(value, options.log_level)) {
        error = "--log-level needs DEBUG, INFO, WARN or ERROR, not '" + value +
                "'.";
        return false;
      }
    } else if (arg == "--replay") {
      options.replay = true;
    } else if (arg == "--doctor") {
      options.doctor = true;
    } else if (arg == "--version") {
      options.version = true;
    } else if (arg == "--help" || arg == "-h") {
      options.help = true;
    } else {
      error = "Unknown option '" + arg + "'. Run regservice --help.";
      return false;
    }
  }
  if (options.replay && options.scenario.empty()) {
    error = "--replay needs --scenario <name> too.";
    return false;
  }
  return true;
}

std::string CommandLineHelp() {
  return "Usage: regservice [options]\n"
         "\n"
         "  --data-dir <path>    Folder with the CSV files\n"
         "  --port <n>           Port to listen on (default: config.csv, "
         "else 8080)\n"
         "  --scenario <name>    Load scenarios/<name>.csv\n"
         "  --replay             With --scenario: send its requests, then "
         "exit\n"
         "  --log-level <level>  DEBUG, INFO, WARN or ERROR (default INFO)\n"
         "  --doctor             Check your setup and exit\n"
         "  --version            Print the version and exit\n"
         "  --help               Print this list and exit\n";
}
