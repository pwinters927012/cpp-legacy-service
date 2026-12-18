// RegistrationService: the enroll, drop, schedule and waitlist rules.

#include "core/registration_service.h"

#include <sstream>

#include "core/term.h"
#include "legacy_bridge/legacy_bridge.h"

// Every log line from this class names this component.
const char kComponent[] = "RegistrationService";

RegistrationService::RegistrationService(const TermConfig& config,
                                         Catalog& catalog,
                                         std::vector<Enrollment>& enrollments,
                                         Clock& clock, HoldChecker& holds,
                                         CatalogStore& store, Logger& logger)
    : config_(config),
      catalog_(catalog),
      enrollments_(enrollments),
      clock_(clock),
      holds_(holds),
      store_(store),
      logger_(logger) {
  // Count the seats each section already has filled.
  std::vector<int> enrolled_counts(catalog_.SectionCount(), 0);
  int waitlisted = 0;
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    int index = catalog_.FindSection(enrollments_.at(i).section_id());
    if (index == -1) {
      logger_.Log(LogLevel::kWarn, kComponent, "",
                  "enrollment for unknown section " +
                      enrollments_.at(i).section_id() +
                      " student=" + enrollments_.at(i).student_id());
    } else if (enrollments_.at(i).status() == kStatusEnrolled) {
      enrolled_counts.at(index) += 1;
    }
  }

  // Load the legacy section table, then the waitlists in file order.
  LegacyReset();
  for (int i = 0; i < catalog_.SectionCount(); ++i) {
    Section& section = catalog_.SectionAt(i);
    section.set_enrolled(enrolled_counts.at(i));
    if (LegacyAddSection(section.id(), section.course_code(),
                         section.capacity(), section.enrolled()) < 0) {
      logger_.Log(LogLevel::kError, kComponent, "",
                  "legacy table refused section " + section.id());
    }
  }
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    if (enrollments_.at(i).status() == kStatusWaitlisted) {
      if (LegacyWaitlistAdd(enrollments_.at(i).section_id(),
                            enrollments_.at(i).student_id()) < 0) {
        logger_.Log(LogLevel::kWarn, kComponent, "",
                    "could not load waitlist entry section=" +
                        enrollments_.at(i).section_id() +
                        " student=" + enrollments_.at(i).student_id());
      } else {
        ++waitlisted;
      }
    }
  }

  std::ostringstream message;
  message << "loaded courses=" << catalog_.CourseCount()
          << " sections=" << catalog_.SectionCount()
          << " students=" << catalog_.StudentCount()
          << " enrollments=" << enrollments_.size()
          << " waitlisted=" << waitlisted << " term=" << config_.term
          << " max_credits=" << config_.max_credits;
  logger_.Log(LogLevel::kInfo, kComponent, "", message.str());
}

Result RegistrationService::Enroll(const std::string& student_id,
                                   const std::string& section_id,
                                   const std::string& term,
                                   const std::string& request_id,
                                   Enrollment& out) {
  // Read the clock once, so every check and log line for this request
  // uses the same time.
  std::string now = clock_.Now();
  std::string details =
      "student=" + student_id + " section=" + section_id + " term=" + term;
  logger_.Log(LogLevel::kDebug, kComponent, request_id,
              "enroll start " + details + " now=" + now);

  // 1. Term format.
  if (!IsValidTerm(term)) {
    return Reject("enroll", request_id, "BAD_TERM",
                  "Term \"" + term +
                      "\" isn't valid. Use a year and SP, SU or FA, like " +
                      config_.term + ".",
                  details);
  }

  // 2. Term open for registration right now.
  if (!IsRegistrationOpen(term, now)) {
    return Reject("enroll", request_id, "CLOSED",
                  "Registration for " + term + " isn't open right now.",
                  details + " now=" + now +
                      " opens=" + config_.registration_opens +
                      " closes=" + config_.registration_closes);
  }

  // 3. Student exists.
  int student_index = catalog_.FindStudent(student_id);
  if (student_index == -1) {
    return Reject("enroll", request_id, "NOT_FOUND",
                  "Student " + student_id + " wasn't found.", details);
  }
  const Student& student = catalog_.StudentAt(student_index);

  // 4. Section exists in this term.
  int section_index = catalog_.FindSection(section_id);
  if (section_index == -1) {
    return Reject("enroll", request_id, "NOT_FOUND",
                  "Section " + section_id + " wasn't found.", details);
  }
  const Section& section = catalog_.SectionAt(section_index);
  if (section.term() != term) {
    return Reject("enroll", request_id, "NOT_FOUND",
                  "Section " + section_id + " isn't offered in " + term + ".",
                  details + " section_term=" + section.term());
  }
  int course_index = catalog_.FindCourse(section.course_code());
  if (course_index == -1) {
    return Reject("enroll", request_id, "NOT_FOUND",
                  "Course " + section.course_code() + " wasn't found.",
                  details);
  }
  const Course& course = catalog_.CourseAt(course_index);

  // 5. No account hold.
  if (holds_.HasHold(student_id)) {
    return Reject("enroll", request_id, "HOLD",
                  "Student " + student_id + " has an account hold.",
                  details + " hold=" + holds_.Reason(student_id));
  }

  // 6. Direct prereqs finished.
  for (size_t i = 0; i < course.prereqs().size(); ++i) {
    const std::string& prereq = course.prereqs().at(i);
    if (!student.HasCompleted(prereq)) {
      return Reject(
          "enroll", request_id, "PREREQ",
          "Student " + student_id + " needs " + prereq + " before taking " +
              course.code() + ".",
          details + " course=" + course.code() + " missing=" + prereq);
    }
  }

  // 7. Not already in this course for the term.
  if (HasActiveCourse(student_id, course.code(), term)) {
    return Reject("enroll", request_id, "DUPLICATE",
                  "Student " + student_id + " is already in " + course.code() +
                      " for " + term + ".",
                  details + " course=" + course.code());
  }

  // 8. Credits stay at or under the limit. Waitlisted courses count too,
  // since the student can move into a seat later.
  int current = ActiveCredits(student_id, term);
  int total = current + course.credits();
  if (total > config_.max_credits) {
    std::ostringstream message;
    message << "Adding " << course.code() << " would put student " << student_id
            << " at " << total << " credits. The limit is "
            << config_.max_credits << ".";
    std::ostringstream more;
    more << details << " current_credits=" << current
         << " course_credits=" << course.credits();
    return Reject("enroll", request_id, "CREDITS", message.str(), more.str());
  }

  // 9. Seat open, or else the waitlist. The legacy module does this part.
  int legacy_result = LegacyEnroll(student_id, section_id);

  std::string status;
  std::ostringstream message;
  if (legacy_result == REG_ENROLLED) {
    status = kStatusEnrolled;
    message << "Student " << student_id << " is enrolled in section "
            << section_id << ".";
  } else if (legacy_result == REG_WAITLISTED) {
    status = kStatusWaitlisted;
    message << "Section " << section_id << " is full. Student " << student_id
            << " is number " << LegacyWaitlistPosition(section_id, student_id)
            << " on the waitlist.";
  } else if (legacy_result == ERR_FULL) {
    return Reject("enroll", request_id, "FULL",
                  "Section " + section_id + " and its waitlist are full.",
                  details);
  } else {
    std::ostringstream more;
    more << details << " legacy_result=" << legacy_result;
    logger_.Log(LogLevel::kError, kComponent, request_id,
                "enroll failed in legacy module " + more.str());
    return MakeError("INTERNAL", "Something went wrong. Try again.");
  }

  SyncSeatCount(section_index);
  out = Enrollment(student_id, section_id, status, now, request_id);
  enrollments_.push_back(out);
  Save(request_id);

  std::ostringstream log_line;
  log_line << "enroll ok " << details << " status=" << status
           << " seats_left=" << LegacySeatsLeft(section_id)
           << " waitlist=" << LegacyWaitlistLength(section_id)
           << " credits=" << total;
  logger_.Log(LogLevel::kInfo, kComponent, request_id, log_line.str());
  return MakeOk(status, message.str());
}

Result RegistrationService::Drop(const std::string& student_id,
                                 const std::string& section_id,
                                 const std::string& term,
                                 const std::string& request_id) {
  std::string details =
      "student=" + student_id + " section=" + section_id + " term=" + term;

  int section_index = catalog_.FindSection(section_id);
  int enrollment_index = FindActiveEnrollment(student_id, section_id);
  if (section_index == -1 || enrollment_index == -1 ||
      catalog_.SectionAt(section_index).term() != term) {
    return Reject("drop", request_id, "NOT_FOUND",
                  "Student " + student_id +
                      " isn't enrolled or waitlisted in section " + section_id +
                      " for " + term + ".",
                  details);
  }

  std::string old_status = enrollments_.at(enrollment_index).status();
  std::string promoted_id;
  int legacy_result = LegacyDrop(student_id, section_id, promoted_id);
  if (legacy_result < 0) {
    std::ostringstream more;
    more << details << " legacy_result=" << legacy_result;
    logger_.Log(LogLevel::kError, kComponent, request_id,
                "drop failed in legacy module " + more.str());
    return MakeError("INTERNAL", "Something went wrong. Try again.");
  }

  std::string now = clock_.Now();
  Enrollment& dropped = enrollments_.at(enrollment_index);
  dropped.set_status(kStatusDropped);
  dropped.set_timestamp(now);
  dropped.set_request_id(request_id);

  if (!promoted_id.empty()) {
    int promoted_index = FindActiveEnrollment(promoted_id, section_id);
    if (promoted_index == -1) {
      logger_.Log(LogLevel::kWarn, kComponent, request_id,
                  "promoted student has no waitlist record student=" +
                      promoted_id + " section=" + section_id);
    } else {
      Enrollment& moved = enrollments_.at(promoted_index);
      moved.set_status(kStatusEnrolled);
      moved.set_timestamp(now);
      moved.set_request_id(request_id);
      logger_.Log(LogLevel::kInfo, kComponent, request_id,
                  "waitlist promoted student=" + promoted_id +
                      " section=" + section_id);
    }
  }

  SyncSeatCount(section_index);
  Save(request_id);

  std::ostringstream log_line;
  log_line << "drop ok " << details << " was=" << old_status
           << " seats_left=" << LegacySeatsLeft(section_id)
           << " waitlist=" << LegacyWaitlistLength(section_id);
  logger_.Log(LogLevel::kInfo, kComponent, request_id, log_line.str());
  return MakeOk(kStatusDropped, "Student " + student_id + " dropped section " +
                                    section_id + ".");
}

Result RegistrationService::GetSchedule(const std::string& student_id,
                                        const std::string& term,
                                        const std::string& request_id,
                                        Schedule& out) {
  if (catalog_.FindStudent(student_id) == -1) {
    return Reject("schedule", request_id, "NOT_FOUND",
                  "Student " + student_id + " wasn't found.",
                  "student=" + student_id + " term=" + term);
  }

  out = Schedule(student_id, term);
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    const Enrollment& enrollment = enrollments_.at(i);
    if (enrollment.student_id() != student_id || !enrollment.IsActive()) {
      continue;
    }
    int section_index = catalog_.FindSection(enrollment.section_id());
    if (section_index == -1) {
      continue;
    }
    const Section& section = catalog_.SectionAt(section_index);
    if (section.term() != term) {
      continue;
    }
    int course_index = catalog_.FindCourse(section.course_code());
    if (course_index == -1) {
      out.Add(enrollment, section.course_code(), "", 0);
    } else {
      const Course& course = catalog_.CourseAt(course_index);
      out.Add(enrollment, course.code(), course.title(), course.credits());
    }
  }

  std::ostringstream log_line;
  log_line << "schedule student=" << student_id << " term=" << term
           << " items=" << out.items().size()
           << " credits=" << out.TotalCredits();
  logger_.Log(LogLevel::kInfo, kComponent, request_id, log_line.str());
  return MakeOk("OK", "");
}

Result RegistrationService::GetWaitlist(const std::string& section_id,
                                        const std::string& request_id,
                                        std::vector<std::string>& out) {
  int length = LegacyWaitlist(section_id, out);
  if (length < 0) {
    return Reject("waitlist", request_id, "NOT_FOUND",
                  "Section " + section_id + " wasn't found.",
                  "section=" + section_id);
  }

  std::ostringstream log_line;
  log_line << "waitlist section=" << section_id << " length=" << out.size();
  logger_.Log(LogLevel::kInfo, kComponent, request_id, log_line.str());
  return MakeOk("OK", "");
}

Result RegistrationService::SectionsForTerm(const std::string& term,
                                            const std::string& request_id,
                                            std::vector<int>& out) {
  if (!IsValidTerm(term)) {
    return Reject("courses", request_id, "BAD_TERM",
                  "Term \"" + term +
                      "\" isn't valid. Use a year and SP, SU or FA, like " +
                      config_.term + ".",
                  "term=" + term);
  }
  out = catalog_.SectionsForTerm(term);

  std::ostringstream log_line;
  log_line << "courses term=" << term << " sections=" << out.size();
  logger_.Log(LogLevel::kInfo, kComponent, request_id, log_line.str());
  return MakeOk("OK", "");
}

Result RegistrationService::Reject(const std::string& action,
                                   const std::string& request_id,
                                   const std::string& code,
                                   const std::string& message,
                                   const std::string& details) {
  logger_.Log(LogLevel::kWarn, kComponent, request_id,
              action + " rejected code=" + code + " " + details);
  return MakeError(code, message);
}

bool RegistrationService::IsRegistrationOpen(const std::string& term,
                                             const std::string& now) const {
  if (term != config_.term) {
    return false;
  }
  return now >= config_.registration_opens &&
         now <= config_.registration_closes;
}

int RegistrationService::ActiveCredits(const std::string& student_id,
                                       const std::string& term) const {
  int total = 0;
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    const Enrollment& enrollment = enrollments_.at(i);
    if (enrollment.student_id() != student_id || !enrollment.IsActive()) {
      continue;
    }
    int section_index = catalog_.FindSection(enrollment.section_id());
    if (section_index == -1 ||
        catalog_.SectionAt(section_index).term() != term) {
      continue;
    }
    int course_index =
        catalog_.FindCourse(catalog_.SectionAt(section_index).course_code());
    if (course_index != -1) {
      total += catalog_.CourseAt(course_index).credits();
    }
  }
  return total;
}

int RegistrationService::FindActiveEnrollment(
    const std::string& student_id, const std::string& section_id) const {
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    const Enrollment& enrollment = enrollments_.at(i);
    if (enrollment.student_id() == student_id &&
        enrollment.section_id() == section_id && enrollment.IsActive()) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

bool RegistrationService::HasActiveCourse(const std::string& student_id,
                                          const std::string& course_code,
                                          const std::string& term) const {
  for (size_t i = 0; i < enrollments_.size(); ++i) {
    const Enrollment& enrollment = enrollments_.at(i);
    if (enrollment.student_id() != student_id || !enrollment.IsActive()) {
      continue;
    }
    int section_index = catalog_.FindSection(enrollment.section_id());
    if (section_index == -1) {
      continue;
    }
    const Section& section = catalog_.SectionAt(section_index);
    if (section.term() == term && section.course_code() == course_code) {
      return true;
    }
  }
  return false;
}

void RegistrationService::SyncSeatCount(int section_index) {
  Section& section = catalog_.SectionAt(section_index);
  int enrolled = LegacyEnrolled(section.id());
  if (enrolled >= 0) {
    section.set_enrolled(enrolled);
  }
}

void RegistrationService::Save(const std::string& request_id) {
  if (!store_.SaveEnrollments(enrollments_)) {
    logger_.Log(LogLevel::kError, kComponent, request_id,
                "could not save enrollments");
  }
}
