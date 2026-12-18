#ifndef SRC_INTERFACES_HOLD_CHECKER_H_
#define SRC_INTERFACES_HOLD_CHECKER_H_

#include <string>

// Answers "does this student have an account hold?" Holds come from the
// Bursar's office.
class HoldChecker {
 public:
  virtual ~HoldChecker() = default;

  virtual bool HasHold(const std::string& student_id) = 0;

  // The hold type, like "BURSAR". Empty if the student has no hold.
  virtual std::string Reason(const std::string& student_id) = 0;
};

#endif  // SRC_INTERFACES_HOLD_CHECKER_H_
