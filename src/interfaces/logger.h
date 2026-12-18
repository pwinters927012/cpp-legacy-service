#ifndef SRC_INTERFACES_LOGGER_H_
#define SRC_INTERFACES_LOGGER_H_

#include <string>

enum class LogLevel { kDebug, kInfo, kWarn, kError };

// Writes one log line per event, like:
// 2027-01-11T07:00:03 INFO  [Enroll] req=0042 student=104233 checking holds
class Logger {
 public:
  virtual ~Logger() = default;

  // component is the class name, like "Enroll" or "HoldChecker".
  // request_id is "0001", "0002", ... Pass "" for a line that isn't part of
  // a request; it shows up as req=----.
  virtual void Log(LogLevel level, const std::string& component,
                   const std::string& request_id,
                   const std::string& message) = 0;
};

// "DEBUG", "INFO", "WARN" or "ERROR".
std::string LogLevelName(LogLevel level);

// Turns "DEBUG", "INFO", "WARN" or "ERROR" into a level. Returns false if the
// text isn't one of those.
bool ParseLogLevel(const std::string& text, LogLevel& level);

#endif  // SRC_INTERFACES_LOGGER_H_
