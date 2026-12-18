#include "fakes/fake_logger.h"

#include "real/log_format.h"

void FakeLogger::Log(LogLevel level, const std::string& component,
                     const std::string& request_id,
                     const std::string& message) {
  lines_.push_back(FormatLogLine("", level, component, request_id, message));
}

bool FakeLogger::Contains(const std::string& text) const {
  return Count(text) > 0;
}

int FakeLogger::Count(const std::string& text) const {
  int found = 0;
  for (const std::string& line : lines_) {
    if (line.find(text) != std::string::npos) ++found;
  }
  return found;
}
