#ifndef SRC_FAKES_FAKE_CLOCK_H_
#define SRC_FAKES_FAKE_CLOCK_H_

#include <string>

#include "interfaces/clock.h"

// A clock for tests and scenarios. It starts at a time you pick. Each call to
// Now() returns the current fake time, then moves it forward by
// step_seconds. A step of 0 freezes the clock.
class FakeClock : public Clock {
 public:
  // start looks like "2027-01-11T06:59:50".
  explicit FakeClock(const std::string& start = "2027-01-11T08:00:00",
                     int step_seconds = 0);

  std::string Now() const override;

  void SetTime(const std::string& time);
  void SetStepSeconds(int step_seconds);
  void AdvanceSeconds(long long seconds);

  // The time the next Now() call returns, without moving the clock.
  std::string Peek() const;

  int CallCount() const { return call_count_; }

  // Returns true if time looks like "2027-01-11T06:59:50" and is a real
  // date and time.
  static bool IsValidTime(const std::string& time);

 private:
  mutable long long seconds_;  // Seconds since 1970-01-01T00:00:00.
  int step_seconds_;
  mutable int call_count_ = 0;
};

#endif  // SRC_FAKES_FAKE_CLOCK_H_
