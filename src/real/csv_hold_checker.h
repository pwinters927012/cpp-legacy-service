#ifndef SRC_REAL_CSV_HOLD_CHECKER_H_
#define SRC_REAL_CSV_HOLD_CHECKER_H_

#include <string>
#include <vector>

#include "interfaces/hold_checker.h"

// Reads holds.csv, the file the Bursar's office sends us.
// Columns: student_id,hold_type,placed_on
class CsvHoldChecker : public HoldChecker {
 public:
  explicit CsvHoldChecker(const std::string& path);

  bool HasHold(const std::string& student_id) override;
  std::string Reason(const std::string& student_id) override;

  // False if the file couldn't be read.
  bool IsLoaded() const { return loaded_; }
  int HoldCount() const { return static_cast<int>(student_ids_.size()); }

 private:
  int FindHold(const std::string& student_id) const;

  std::vector<std::string> student_ids_;
  std::vector<std::string> hold_types_;
  bool loaded_ = false;
};

#endif  // SRC_REAL_CSV_HOLD_CHECKER_H_
