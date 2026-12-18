#ifndef SRC_SCENARIO_SCENARIO_H_
#define SRC_SCENARIO_SCENARIO_H_

#include <string>
#include <vector>

// Settings read from scenarios/<name>.csv. Each line is key,value and #
// starts a comment. Keys:
//
//   use.clock, use.notifier, use.holds, use.catalog   real or fake
//   clock.start          2027-01-11T06:59:50
//   clock.step_seconds   seconds added per Now() call, 0 freezes the clock
//   notifier.fail_on     3 makes the third send fail, "all" fails every send
//   holds.student        104233 gets a hold (repeat for more students)
//   request              POST /enroll?student=104233&section=30117&term=2027SP
//                        (repeat; --replay sends them in order)
//
// If scenarios/<name>/ exists, a CSV file there replaces the file with the
// same name in data/.
struct Scenario {
  std::string name;
  std::string file_path;
  std::string overlay_dir;  // "" if the scenario has no folder.

  bool fake_clock = true;
  bool fake_notifier = true;
  bool fake_holds = false;
  bool fake_catalog = false;

  std::string clock_start;  // "" means start when registration opens.
  int clock_step_seconds = 0;

  int notifier_fail_on = 0;  // 0 means no send fails.
  bool notifier_fail_all = false;

  std::vector<std::string> hold_students;
  std::vector<std::string> requests;
};

// Reads scenario_dir/<name>.csv into scenario. On a problem, returns false
// and puts a sentence for the user in error.
bool LoadScenario(const std::string& scenario_dir, const std::string& name,
                  Scenario& scenario, std::string& error);

#endif  // SRC_SCENARIO_SCENARIO_H_
