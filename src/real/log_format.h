#ifndef SRC_REAL_LOG_FORMAT_H_
#define SRC_REAL_LOG_FORMAT_H_

#include <string>

#include "interfaces/logger.h"

// Builds one log line:
// 2027-01-11T07:00:03 INFO  [Enroll] req=0042 student=104233 checking holds
// If time is empty, the line starts at the level.
std::string FormatLogLine(const std::string& time, LogLevel level,
                          const std::string& component,
                          const std::string& request_id,
                          const std::string& message);

#endif  // SRC_REAL_LOG_FORMAT_H_
