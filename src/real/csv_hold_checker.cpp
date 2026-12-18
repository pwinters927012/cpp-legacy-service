#include "real/csv_hold_checker.h"

#include "real/csv_reader.h"

CsvHoldChecker::CsvHoldChecker(const std::string& path) {
  CsvReader reader;
  if (!reader.Open(path)) {
    return;
  }
  if (!reader.HasColumns({"student_id", "hold_type"})) {
    return;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    student_ids_.push_back(reader.Field(row, "student_id"));
    hold_types_.push_back(reader.Field(row, "hold_type"));
  }
  loaded_ = true;
}

bool CsvHoldChecker::HasHold(const std::string& student_id) {
  return FindHold(student_id) >= 0;
}

std::string CsvHoldChecker::Reason(const std::string& student_id) {
  int index = FindHold(student_id);
  if (index < 0) {
    return "";
  }
  return hold_types_[index];
}

int CsvHoldChecker::FindHold(const std::string& student_id) const {
  for (size_t i = 0; i < student_ids_.size(); ++i) {
    if (student_ids_[i] == student_id) {
      return static_cast<int>(i);
    }
  }
  return -1;
}
