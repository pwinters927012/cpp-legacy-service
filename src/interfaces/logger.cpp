#include "interfaces/logger.h"

std::string LogLevelName(LogLevel level) {
  switch (level) {
    case LogLevel::kDebug:
      return "DEBUG";
    case LogLevel::kInfo:
      return "INFO";
    case LogLevel::kWarn:
      return "WARN";
    case LogLevel::kError:
      return "ERROR";
  }
  return "INFO";
}

bool ParseLogLevel(const std::string& text, LogLevel& level) {
  if (text == "DEBUG") {
    level = LogLevel::kDebug;
  } else if (text == "INFO") {
    level = LogLevel::kInfo;
  } else if (text == "WARN") {
    level = LogLevel::kWarn;
  } else if (text == "ERROR") {
    level = LogLevel::kError;
  } else {
    return false;
  }
  return true;
}
