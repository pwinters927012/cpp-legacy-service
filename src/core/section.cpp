// Section: one offering of a course in one term.

#include "core/section.h"

Section::Section() : capacity_(0), enrolled_(0) {}

Section::Section(const std::string& id, const std::string& course_code,
                 const std::string& term, const std::string& type, int capacity,
                 int enrolled, const std::string& days, const std::string& time,
                 const std::string& instructor)
    : id_(id),
      course_code_(course_code),
      term_(term),
      type_(type),
      capacity_(capacity),
      enrolled_(enrolled),
      days_(days),
      time_(time),
      instructor_(instructor) {}
