#ifndef SRC_STARTUP_DOCTOR_H_
#define SRC_STARTUP_DOCTOR_H_

#include <string>

// What --doctor checks.
struct DoctorSettings {
  std::string data_dir;
  std::string scenario_dir;
  std::string log_dir;
  std::string scenario;  // "" if none was given.
  int port = 0;          // 0 means read config.csv, else 8080.
};

// Prints one line per check, with OK or what to fix. Returns true if every
// check passed.
bool RunDoctor(const DoctorSettings& settings);

#endif  // SRC_STARTUP_DOCTOR_H_
