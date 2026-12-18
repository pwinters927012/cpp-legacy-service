#ifndef SRC_REAL_SYSTEM_CLOCK_H_
#define SRC_REAL_SYSTEM_CLOCK_H_

#include <string>

#include "interfaces/clock.h"

// Reads the time from the computer's clock.
class SystemClock : public Clock {
 public:
  std::string Now() const override;
};

#endif  // SRC_REAL_SYSTEM_CLOCK_H_
