# Infrastructure: interfaces, real and fake versions, scenarios, startup and
# the HTTP server. core/, legacy/ and api/ handlers list their own files.
target_sources(regservice_lib PRIVATE
  api/api_types.cpp
  api/server.cpp
  fakes/fake_catalog_store.cpp
  fakes/fake_clock.cpp
  fakes/fake_hold_checker.cpp
  fakes/fake_logger.cpp
  fakes/fake_notifier.cpp
  interfaces/logger.cpp
  real/csv_catalog_store.cpp
  real/csv_hold_checker.cpp
  real/csv_reader.cpp
  real/data_folder.cpp
  real/file_logger.cpp
  real/log_format.cpp
  real/outbox_notifier.cpp
  real/system_clock.cpp
  scenario/scenario.cpp
  startup/app_config.cpp
  startup/command_line.cpp
  startup/doctor.cpp
)
