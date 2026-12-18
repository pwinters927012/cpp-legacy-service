#include "startup/doctor.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

#include "api/server.h"
#include "build_info.h"
#include "real/csv_reader.h"
#include "scenario/scenario.h"
#include "startup/app_config.h"
#include "version.h"

namespace {

const char* const kDataFiles[] = {
    "config.csv",      "courses.csv",     "sections.csv", "students.csv",
    "transcripts.csv", "enrollments.csv", "holds.csv",
};

class CheckList {
 public:
  void Pass(const std::string& text) { std::cout << "[OK]  " << text << "\n"; }
  void Fail(const std::string& text) {
    std::cout << "[FIX] " << text << "\n";
    ++failures_;
  }
  int failures() const { return failures_; }

 private:
  int failures_ = 0;
};

std::string CppStandard() {
#if defined(_MSVC_LANG)
  const long standard = _MSVC_LANG;
#else
  const long standard = __cplusplus;
#endif
  if (standard >= 202002L) return "C++20";
  if (standard >= 201703L) return "C++17";
  return "older than C++17";
}

}  // namespace

bool RunDoctor(const DoctorSettings& settings) {
  namespace fs = std::filesystem;
  std::error_code ignored;
  CheckList checks;

  std::cout << "regservice " << kVersion << " doctor\n";
  checks.Pass(std::string("Operating system: ") + kSystemName);
  checks.Pass(std::string("Built with: ") + kCompilerName);
  if (CppStandard() == "older than C++17") {
    checks.Fail(
        "C++ standard: older than C++17. Delete build/ and build again.");
  } else {
    checks.Pass("C++ standard: " + CppStandard());
  }

  // Data folder and every CSV in it.
  const bool data_found = fs::is_directory(settings.data_dir, ignored);
  if (data_found) {
    checks.Pass("Data folder: " + settings.data_dir);
  } else {
    checks.Fail("Can't find the data folder at " + settings.data_dir +
                ". Pass the right one with --data-dir <path>.");
  }
  if (data_found) {
    for (const char* name : kDataFiles) {
      CsvReader reader;
      const std::string path = settings.data_dir + "/" + name;
      if (reader.Open(path) && !reader.Header().empty()) {
        checks.Pass(std::string("Readable: ") + name);
      } else {
        checks.Fail(std::string("Can't read ") + name + " in " +
                    settings.data_dir + ". Get a fresh copy with git.");
      }
    }
  }

  // Logs folder.
  fs::create_directories(settings.log_dir, ignored);
  const std::string probe_path = settings.log_dir + "/.doctor_check";
  bool logs_ok = false;
  {
    std::ofstream probe(probe_path);
    logs_ok = probe.is_open() && (probe << "ok\n");
  }
  fs::remove(probe_path, ignored);
  if (logs_ok) {
    checks.Pass("Logs folder is writable: " + settings.log_dir);
  } else {
    checks.Fail("Can't write to the logs folder at " + settings.log_dir +
                ". Check that the folder isn't read-only.");
  }

  // Port.
  int port = settings.port;
  if (port == 0) {
    AppConfig config;
    std::string error;
    port = LoadAppConfig(settings.data_dir + "/config.csv", config, error)
               ? config.port
               : 8080;
  }
  const std::string port_text = std::to_string(port);
  if (Server::IsPortFree(port)) {
    checks.Pass("Port " + port_text + " is free");
  } else {
    checks.Fail("Port " + port_text +
                " is already in use. Stop the other copy of regservice, or "
                "run with --port " +
                std::to_string(port == 65535 ? 8081 : port + 1) + ".");
  }

  // Scenarios.
  if (fs::is_directory(settings.scenario_dir, ignored)) {
    checks.Pass("Scenario folder: " + settings.scenario_dir);
  } else {
    checks.Fail("Can't find the scenario folder at " + settings.scenario_dir +
                ". Get a fresh copy with git.");
  }
  if (!settings.scenario.empty()) {
    Scenario scenario;
    std::string error;
    if (LoadScenario(settings.scenario_dir, settings.scenario, scenario,
                     error)) {
      checks.Pass("Scenario loads: " + settings.scenario);
    } else {
      checks.Fail(error);
    }
  }

  if (checks.failures() == 0) {
    std::cout << "All checks passed.\n";
    return true;
  }
  std::cout << checks.failures()
            << (checks.failures() == 1 ? " check needs" : " checks need")
            << " a fix. See docs/troubleshooting.md.\n";
  return false;
}
