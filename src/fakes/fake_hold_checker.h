#ifndef SRC_FAKES_FAKE_HOLD_CHECKER_H_
#define SRC_FAKES_FAKE_HOLD_CHECKER_H_

#include <string>
#include <vector>

#include "interfaces/hold_checker.h"

// A hold checker for tests and scenarios. Only the students you add have a
// hold.
class FakeHoldChecker : public HoldChecker {
 public:
  bool HasHold(const std::string& student_id) override;
  std::string Reason(const std::string& student_id) override;

  void AddHold(const std::string& student_id,
               const std::string& reason = "BURSAR");
  void Clear();

  // How many times HasHold() was called.
  int CheckCount() const { return check_count_; }

 private:
  struct Hold {
    std::string student_id;
    std::string reason;
  };
  std::vector<Hold> holds_;
  int check_count_ = 0;
};

#endif  // SRC_FAKES_FAKE_HOLD_CHECKER_H_
