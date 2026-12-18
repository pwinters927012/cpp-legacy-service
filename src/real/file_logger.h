#ifndef SRC_REAL_FILE_LOGGER_H_
#define SRC_REAL_FILE_LOGGER_H_

#include <fstream>
#include <string>

#include "interfaces/clock.h"
#include "interfaces/logger.h"

// Writes log lines to a file and to the terminal. Lines below min_level are
// skipped. The file starts empty each run.
class FileLogger : public Logger {
 public:
  FileLogger(const Clock& clock, const std::string& path, LogLevel min_level);

  void Log(LogLevel level, const std::string& component,
           const std::string& request_id, const std::string& message) override;

  // False if the log file couldn't be opened.
  bool IsOpen() const;

 private:
  const Clock& clock_;
  std::ofstream file_;
  LogLevel min_level_;
};

#endif  // SRC_REAL_FILE_LOGGER_H_
