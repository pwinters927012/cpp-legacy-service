#include "scenario/scenario.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "fakes/fake_clock.h"

namespace {

const char kHelp[] = " See docs/troubleshooting.md.";

std::string Trim(const std::string& text) {
  const char* space = " \t\r\n";
  size_t start = text.find_first_not_of(space);
  if (start == std::string::npos) return "";
  size_t end = text.find_last_not_of(space);
  return text.substr(start, end - start + 1);
}

bool ParseRealOrFake(const std::string& value, bool& fake) {
  if (value == "fake") {
    fake = true;
    return true;
  }
  if (value == "real") {
    fake = false;
    return true;
  }
  return false;
}

bool ParseWholeNumber(const std::string& value, int& number) {
  if (value.empty() || value.size() > 9) return false;
  for (char c : value) {
    if (c < '0' || c > '9') return false;
  }
  number = std::stoi(value);
  return true;
}

}  // namespace

bool LoadScenario(const std::string& scenario_dir, const std::string& name,
                  Scenario& scenario, std::string& error) {
  namespace fs = std::filesystem;
  scenario = Scenario();
  scenario.name = name;

  const std::string shown_file = "scenarios/" + name + ".csv";
  bool bad_name = name.empty() || name.find('/') != std::string::npos ||
                  name.find('\\') != std::string::npos ||
                  name.find("..") != std::string::npos;
  scenario.file_path = scenario_dir + "/" + name + ".csv";
  std::ifstream file;
  if (!bad_name) file.open(scenario.file_path);
  if (bad_name || !file.is_open()) {
    error = "Unknown scenario '" + name + "'." + kHelp;
    return false;
  }

  std::error_code ignored;
  const fs::path overlay = fs::path(scenario_dir) / name;
  if (fs::is_directory(overlay, ignored)) {
    scenario.overlay_dir = overlay.generic_string();
  }

  std::string line;
  int line_number = 0;
  while (std::getline(file, line)) {
    ++line_number;
    std::string text = Trim(line);
    if (text.empty() || text[0] == '#') continue;

    size_t comma = text.find(',');
    std::string key = Trim(text.substr(0, comma));
    std::string value =
        comma == std::string::npos ? "" : Trim(text.substr(comma + 1));
    std::ostringstream where;
    where << " in " << shown_file << " line " << line_number << ".";
    const std::string bad_value =
        "Bad value '" + value + "' for '" + key + "'" + where.str() + kHelp;

    bool ok = true;
    if (key == "key" && value == "value" && line_number == 1) {
      continue;  // An optional header row.
    } else if (key == "use.clock") {
      ok = ParseRealOrFake(value, scenario.fake_clock);
    } else if (key == "use.notifier") {
      ok = ParseRealOrFake(value, scenario.fake_notifier);
    } else if (key == "use.holds") {
      ok = ParseRealOrFake(value, scenario.fake_holds);
    } else if (key == "use.catalog") {
      ok = ParseRealOrFake(value, scenario.fake_catalog);
    } else if (key == "clock.start") {
      ok = FakeClock::IsValidTime(value);
      scenario.clock_start = value;
    } else if (key == "clock.step_seconds") {
      ok = ParseWholeNumber(value, scenario.clock_step_seconds);
    } else if (key == "notifier.fail_on") {
      if (value == "all") {
        scenario.notifier_fail_all = true;
      } else {
        ok = ParseWholeNumber(value, scenario.notifier_fail_on) &&
             scenario.notifier_fail_on > 0;
      }
    } else if (key == "holds.student") {
      ok = !value.empty();
      scenario.hold_students.push_back(value);
    } else if (key == "request") {
      ok = !value.empty();
      scenario.requests.push_back(value);
    } else {
      error = "Unknown key '" + key + "'" + where.str() + kHelp;
      return false;
    }
    if (!ok) {
      error = bad_value;
      return false;
    }
  }
  return true;
}
