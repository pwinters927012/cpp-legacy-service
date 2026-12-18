#include "real/system_clock.h"

#include <ctime>

std::string SystemClock::Now() const {
  std::time_t seconds = std::time(nullptr);
  std::tm local = *std::localtime(&seconds);
  char buffer[32];
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &local);
  return buffer;
}
