#ifndef SRC_FAKES_FAKE_LOGGER_H_
#define SRC_FAKES_FAKE_LOGGER_H_

#include <string>
#include <vector>

#include "interfaces/logger.h"

// A logger for tests. It keeps every line in memory, without a time, like:
// INFO  [Enroll] req=0042 result=HOLD status=403
class FakeLogger : public Logger {
 public:
  void Log(LogLevel level, const std::string& component,
           const std::string& request_id, const std::string& message) override;

  const std::vector<std::string>& Lines() const { return lines_; }

  // True if any line contains text.
  bool Contains(const std::string& text) const;

  // How many lines contain text.
  int Count(const std::string& text) const;

  void Clear() { lines_.clear(); }

 private:
  std::vector<std::string> lines_;
};

#endif  // SRC_FAKES_FAKE_LOGGER_H_
