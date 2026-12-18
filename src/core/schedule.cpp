// Schedule: one student's enrollments for a term and their credit total.

#include "core/schedule.h"

Schedule::Schedule() {}

Schedule::Schedule(const std::string& student_id, const std::string& term)
    : student_id_(student_id), term_(term) {}

void Schedule::Add(const Enrollment& enrollment, const std::string& course_code,
                   const std::string& title, int credits) {
  ScheduleItem item;
  item.enrollment = enrollment;
  item.course_code = course_code;
  item.title = title;
  item.credits = credits;
  items_.push_back(item);
}

int Schedule::TotalCredits() const {
  int total = 0;
  for (size_t i = 0; i < items_.size(); ++i) {
    if (items_.at(i).enrollment.status() == kStatusEnrolled) {
      total += items_.at(i).credits;
    }
  }
  return total;
}
