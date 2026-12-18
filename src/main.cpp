// regservice: the course registration web service.
//
// main() reads the command line, picks the real or fake version of each
// outside dependency, loads the data and starts the server. See
// docs/code_map.md for where everything else lives.

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <system_error>
#include <vector>

#include "api/routes.h"
#include "api/server.h"
#include "build_info.h"
#include "core/catalog.h"
#include "core/enrollment.h"
#include "core/registration_service.h"
#include "core/term_config.h"
#include "fakes/fake_catalog_store.h"
#include "fakes/fake_clock.h"
#include "fakes/fake_hold_checker.h"
#include "fakes/fake_notifier.h"
#include "real/csv_catalog_store.h"
#include "real/csv_hold_checker.h"
#include "real/data_folder.h"
#include "real/file_logger.h"
#include "real/outbox_notifier.h"
#include "real/system_clock.h"
#include "scenario/scenario.h"
#include "startup/app_config.h"
#include "startup/command_line.h"
#include "startup/doctor.h"
#include "version.h"

namespace {

const char kHelp[] = " See docs/troubleshooting.md.";

int Fail(const std::string& message) {
  std::cerr << message << std::endl;
  return 1;
}

std::string FakeList(const Scenario& scenario, bool has_scenario) {
  if (!has_scenario) return "none";
  std::string list;
  if (scenario.fake_clock) list += ",clock";
  if (scenario.fake_notifier) list += ",notifier";
  if (scenario.fake_holds) list += ",holds";
  if (scenario.fake_catalog) list += ",catalog";
  return list.empty() ? "none" : list.substr(1);
}

}  // namespace

int main(int argc, char* argv[]) {
  CommandLine options;
  std::string error;
  if (!ParseCommandLine(argc, argv, options, error)) return Fail(error);
  if (options.help) {
    std::cout << CommandLineHelp();
    return 0;
  }
  if (options.version) {
    std::cout << "regservice " << kVersion << std::endl;
    return 0;
  }

  const std::string data_dir =
      options.data_dir.empty() ? kDefaultDataDir : options.data_dir;

  if (options.doctor) {
    DoctorSettings settings;
    settings.data_dir = data_dir;
    settings.scenario_dir = kDefaultScenarioDir;
    settings.log_dir = kDefaultLogDir;
    settings.scenario = options.scenario;
    settings.port = options.port;
    return RunDoctor(settings) ? 0 : 1;
  }

  // Find the data, the scenario and the settings.
  std::error_code ignored;
  if (!std::filesystem::is_directory(data_dir, ignored)) {
    return Fail("Can't find the data folder at " + data_dir + "." + kHelp);
  }
  const bool has_scenario = !options.scenario.empty();
  Scenario scenario;
  if (has_scenario &&
      !LoadScenario(kDefaultScenarioDir, options.scenario, scenario, error)) {
    return Fail(error);
  }
  const DataFolder folder(data_dir, scenario.overlay_dir);
  AppConfig config;
  if (!LoadAppConfig(folder.PathFor("config.csv"), config, error)) {
    return Fail(error);
  }
  const int port = options.port != 0 ? options.port : config.port;

  // Check the port before the log file opens, so a second copy doesn't
  // wipe the log of the copy that's already running.
  if (!options.replay && !Server::IsPortFree(port)) {
    return Fail("Port " + std::to_string(port) + " is already in use." + kHelp);
  }

  // Pick the real or fake version of each outside dependency. Outside a
  // scenario, everything is real.
  SystemClock system_clock;
  FakeClock fake_clock(scenario.clock_start.empty() ? config.registration_opens
                                                    : scenario.clock_start,
                       scenario.clock_step_seconds);
  Clock& clock = has_scenario && scenario.fake_clock
                     ? static_cast<Clock&>(fake_clock)
                     : static_cast<Clock&>(system_clock);

  std::filesystem::create_directories(kDefaultLogDir, ignored);
  FileLogger logger(clock, std::string(kDefaultLogDir) + "/regservice.log",
                    options.log_level);
  if (!logger.IsOpen()) {
    return Fail(std::string("Can't write to the logs folder.") + kHelp);
  }

  OutboxNotifier outbox_notifier(clock, data_dir + "/outbox.csv");
  FakeNotifier fake_notifier;
  fake_notifier.SetFailOn(scenario.notifier_fail_on);
  fake_notifier.SetFailAll(scenario.notifier_fail_all);
  Notifier& notifier = has_scenario && scenario.fake_notifier
                           ? static_cast<Notifier&>(fake_notifier)
                           : static_cast<Notifier&>(outbox_notifier);
  (void)notifier;  // Nothing sends notifications yet.

  CsvHoldChecker csv_holds(folder.PathFor("holds.csv"));
  FakeHoldChecker fake_holds;
  for (const std::string& student_id : scenario.hold_students) {
    fake_holds.AddHold(student_id);
  }
  const bool use_fake_holds = has_scenario && scenario.fake_holds;
  HoldChecker& holds = use_fake_holds ? static_cast<HoldChecker&>(fake_holds)
                                      : static_cast<HoldChecker&>(csv_holds);

  CsvCatalogStore csv_store(folder);
  if (has_scenario) {
    // Scenario runs always start from the seed data and never change the
    // data files, so every run starts the same way.
    csv_store.SetSavePath(
        std::string(kDefaultLogDir) + "/" + scenario.name + "_enrollments.csv",
        false);
  } else {
    // Your changes go to a file git ignores. Delete it to start over from
    // the seed enrollments.csv.
    csv_store.SetSavePath(data_dir + "/enrollments_local.csv", true);
  }
  FakeCatalogStore fake_store;
  CatalogStore& store = has_scenario && scenario.fake_catalog
                            ? static_cast<CatalogStore&>(fake_store)
                            : static_cast<CatalogStore&>(csv_store);

  logger.Log(LogLevel::kInfo, "Startup", "",
             std::string("regservice version=") + kVersion);
  logger.Log(
      LogLevel::kInfo, "Startup", "",
      "data_dir=" + data_dir +
          (scenario.overlay_dir.empty() ? ""
                                        : " overlay=" + scenario.overlay_dir));
  logger.Log(
      LogLevel::kInfo, "Startup", "",
      "scenario=" + (has_scenario ? scenario.name : std::string("none")) +
          " fakes=" + FakeList(scenario, has_scenario));
  logger.Log(LogLevel::kInfo, "Startup", "",
             "term=" + config.term + " opens=" + config.registration_opens +
                 " closes=" + config.registration_closes +
                 " max_credits=" + std::to_string(config.max_credits));

  // Load the data.
  if (!use_fake_holds && !csv_holds.IsLoaded()) {
    logger.Log(LogLevel::kError, "Startup", "",
               "can't read " + folder.PathFor("holds.csv"));
    return Fail("Can't read the data files in " + data_dir +
                ". Run regservice --doctor to see which one." + kHelp);
  }
  Catalog catalog;
  std::vector<Enrollment> enrollments;
  if (!store.Load(catalog) || !store.LoadEnrollments(enrollments)) {
    logger.Log(LogLevel::kError, "Startup", "",
               "can't read " + csv_store.LastError());
    return Fail("Can't read the data files in " + data_dir +
                ". Run regservice --doctor to see which one." + kHelp);
  }
  logger.Log(LogLevel::kInfo, "Startup", "",
             "loaded courses=" + std::to_string(catalog.CourseCount()) +
                 " sections=" + std::to_string(catalog.SectionCount()) +
                 " students=" + std::to_string(catalog.StudentCount()) +
                 " enrollments=" + std::to_string(enrollments.size()));
  if (!(has_scenario && scenario.fake_catalog)) {
    logger.Log(LogLevel::kInfo, "Startup", "",
               "enrollments_file=" + csv_store.LoadedEnrollmentsPath() +
                   " saves_to=" + csv_store.SavePath());
  }

  TermConfig term_config;
  term_config.term = config.term;
  term_config.registration_opens = config.registration_opens;
  term_config.registration_closes = config.registration_closes;
  term_config.max_credits = config.max_credits;
  RegistrationService service(term_config, catalog, enrollments, clock, holds,
                              store, logger);
  Server server(service, logger, RouteTable());

  // --replay: send the scenario's requests, print each response, then exit.
  if (options.replay) {
    for (const std::string& line : scenario.requests) {
      ApiResponse response = server.HandleLine(line);
      std::cout << ">> " << line << "\n<< " << response.status << " "
                << response.body << std::endl;
    }
    logger.Log(
        LogLevel::kInfo, "Startup", "",
        "replay finished requests=" + std::to_string(scenario.requests.size()));
    return 0;
  }

  if (!server.Bind(port)) {
    logger.Log(LogLevel::kError, "Startup", "",
               "port " + std::to_string(port) + " is in use");
    return Fail("Port " + std::to_string(port) + " is already in use." + kHelp);
  }
  logger.Log(LogLevel::kInfo, "Startup", "",
             "listening on http://127.0.0.1:" + std::to_string(port));
  server.Run();
  return 0;
}
