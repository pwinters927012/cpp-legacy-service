#include "startup/app_config.h"

#include <vector>

#include "real/csv_reader.h"

namespace {

const char kHelp[] = " See docs/troubleshooting.md.";

bool ParseNumber(const std::string& text, int& number) {
  if (text.empty() || text.size() > 9) return false;
  for (char c : text) {
    if (c < '0' || c > '9') return false;
  }
  number = std::stoi(text);
  return true;
}

}  // namespace

bool LoadAppConfig(const std::string& path, AppConfig& config,
                   std::string& error) {
  config = AppConfig();
  CsvReader reader;
  if (!reader.Open(path) || !reader.HasColumns({"key", "value"})) {
    error = "Can't read " + path + "." + kHelp;
    return false;
  }
  bool has_term = false;
  bool has_opens = false;
  bool has_closes = false;
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    const std::string key = reader.Field(row, "key");
    const std::string value = reader.Field(row, "value");
    bool ok = true;
    if (key == "term") {
      config.term = value;
      has_term = true;
    } else if (key == "registration_opens") {
      config.registration_opens = value;
      has_opens = true;
    } else if (key == "registration_closes") {
      config.registration_closes = value;
      has_closes = true;
    } else if (key == "max_credits") {
      ok = ParseNumber(value, config.max_credits);
    } else if (key == "port") {
      ok = ParseNumber(value, config.port) && config.port >= 1 &&
           config.port <= 65535;
    }
    if (!ok) {
      error =
          "config.csv has a bad value '" + value + "' for " + key + "." + kHelp;
      return false;
    }
  }
  if (!has_term || !has_opens || !has_closes) {
    error =
        "config.csv needs term, registration_opens and "
        "registration_closes." +
        std::string(kHelp);
    return false;
  }
  return true;
}
