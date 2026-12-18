#ifndef SRC_INTERFACES_CLOCK_H_
#define SRC_INTERFACES_CLOCK_H_

#include <string>

// Tells the time. The real version reads the computer's clock. The fake
// version starts at a time you pick, so tests and scenarios repeat exactly.
class Clock {
 public:
  virtual ~Clock() = default;

  // Local time as "2027-01-11T06:59:50". Times in this format sort the same
  // way as plain strings, so you can compare them with < and >.
  virtual std::string Now() const = 0;
};

#endif  // SRC_INTERFACES_CLOCK_H_
