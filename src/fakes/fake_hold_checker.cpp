#include "fakes/fake_hold_checker.h"

bool FakeHoldChecker::HasHold(const std::string& student_id) {
  ++check_count_;
  for (const Hold& hold : holds_) {
    if (hold.student_id == student_id) return true;
  }
  return false;
}

std::string FakeHoldChecker::Reason(const std::string& student_id) {
  for (const Hold& hold : holds_) {
    if (hold.student_id == student_id) return hold.reason;
  }
  return "";
}

void FakeHoldChecker::AddHold(const std::string& student_id,
                              const std::string& reason) {
  holds_.push_back(Hold{student_id, reason});
}

void FakeHoldChecker::Clear() { holds_.clear(); }
