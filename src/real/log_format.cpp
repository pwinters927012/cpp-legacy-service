#include "real/log_format.h"

#include <iomanip>
#include <sstream>

std::string FormatLogLine(const std::string& time, LogLevel level,
                          const std::string& component,
                          const std::string& request_id,
                          const std::string& message) {
  std::ostringstream line;
  if (!time.empty()) {
    line << time << " ";
  }
  line << std::left << std::setw(5) << LogLevelName(level) << " [" << component
       << "] req=" << (request_id.empty() ? "----" : request_id);
  if (!message.empty()) {
    line << " " << message;
  }
  return line.str();
}
