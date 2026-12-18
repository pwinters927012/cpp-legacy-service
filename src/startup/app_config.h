#ifndef SRC_STARTUP_APP_CONFIG_H_
#define SRC_STARTUP_APP_CONFIG_H_

#include <string>

// Values from data/config.csv (columns key,value).
struct AppConfig {
  std::string term;                 // 2027SP
  std::string registration_opens;   // 2027-01-11T07:00:00
  std::string registration_closes;  // 2027-01-22T17:00:00
  int max_credits = 18;
  int port = 8080;
};

// Reads config.csv at path. On a problem, returns false and puts a sentence
// for the user in error.
bool LoadAppConfig(const std::string& path, AppConfig& config,
                   std::string& error);

#endif  // SRC_STARTUP_APP_CONFIG_H_
