// Enrollment: one student's spot in one section.

#include "core/enrollment.h"

Enrollment::Enrollment() {}

Enrollment::Enrollment(const std::string& student_id,
                       const std::string& section_id, const std::string& status,
                       const std::string& timestamp,
                       const std::string& request_id)
    : student_id_(student_id),
      section_id_(section_id),
      status_(status),
      timestamp_(timestamp),
      request_id_(request_id) {}

bool Enrollment::IsActive() const {
  return status_ == kStatusEnrolled || status_ == kStatusWaitlisted;
}
