#include "real/file_logger.h"

#include <iostream>

#include "real/log_format.h"

FileLogger::FileLogger(const Clock& clock, const std::string& path,
                       LogLevel min_level)
    : clock_(clock), file_(path), min_level_(min_level) {}

void FileLogger::Log(LogLevel level, const std::string& component,
                     const std::string& request_id,
                     const std::string& message) {
  if (level < min_level_) {
    return;
  }
  std::string line =
      FormatLogLine(clock_.Now(), level, component, request_id, message);
  if (file_.is_open()) {
    file_ << line << "\n";
    file_.flush();
  }
  std::cout << line << std::endl;
}

bool FileLogger::IsOpen() const { return file_.is_open(); }
