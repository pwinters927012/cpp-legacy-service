// Student: a student and the courses they've passed.

#include "core/student.h"

Student::Student() {}

Student::Student(const std::string& id, const std::string& name,
                 const std::string& class_year)
    : id_(id), name_(name), class_year_(class_year) {}

void Student::AddCompleted(const std::string& course_code) {
  if (!HasCompleted(course_code)) {
    completed_.push_back(course_code);
  }
}

void Student::RecordGrade(const std::string& course_code,
                          const std::string& grade) {
  if (IsPassingGrade(grade)) {
    AddCompleted(course_code);
  }
}

bool Student::HasCompleted(const std::string& course_code) const {
  for (size_t i = 0; i < completed_.size(); ++i) {
    if (completed_.at(i) == course_code) {
      return true;
    }
  }
  return false;
}

bool IsPassingGrade(const std::string& grade) {
  if (grade == "P") {
    return true;
  }
  if (grade.empty() || grade.size() > 2) {
    return false;
  }
  char letter = grade.at(0);
  if (letter != 'A' && letter != 'B' && letter != 'C' && letter != 'D') {
    return false;
  }
  if (grade.size() == 2) {
    return grade.at(1) == '+' || grade.at(1) == '-';
  }
  return true;
}
