// One student's enrollments for one term, with the course details the
// API shows and the total credits the student is enrolled in.
#ifndef SRC_CORE_SCHEDULE_H_
#define SRC_CORE_SCHEDULE_H_

#include <string>
#include <vector>

#include "core/enrollment.h"

struct ScheduleItem {
  Enrollment enrollment;
  std::string course_code;
  std::string title;
  int credits;
};

class Schedule {
 public:
  Schedule();
  Schedule(const std::string& student_id, const std::string& term);

  const std::string& student_id() const { return student_id_; }
  const std::string& term() const { return term_; }
  const std::vector<ScheduleItem>& items() const { return items_; }

  // Adds one enrollment. Only ENROLLED items count toward the credit total.
  void Add(const Enrollment& enrollment, const std::string& course_code,
           const std::string& title, int credits);

  int TotalCredits() const;

 private:
  std::string student_id_;
  std::string term_;
  std::vector<ScheduleItem> items_;
};

#endif  // SRC_CORE_SCHEDULE_H_
