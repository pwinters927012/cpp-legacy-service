// RegistrationService runs the registration rules. The API handlers call
// it, and it calls the interfaces (Clock, HoldChecker, CatalogStore,
// Logger) and some of the older legacy functions. Each operation returns a
// Result instead of throwing.
#ifndef SRC_CORE_REGISTRATION_SERVICE_H_
#define SRC_CORE_REGISTRATION_SERVICE_H_

#include <string>
#include <vector>

#include "core/catalog.h"
#include "core/enrollment.h"
#include "core/result.h"
#include "core/schedule.h"
#include "core/term_config.h"
#include "interfaces/catalog_store.h"
#include "interfaces/clock.h"
#include "interfaces/hold_checker.h"
#include "interfaces/logger.h"

class RegistrationService {
 public:
  // Counts seats from the enrollments and loads every section and waitlist
  // into the legacy tables.
  RegistrationService(const TermConfig& config, Catalog& catalog,
                      std::vector<Enrollment>& enrollments, Clock& clock,
                      HoldChecker& holds, CatalogStore& store, Logger& logger);

  // Checks the enroll rules in order and either enrolls the student or
  // puts them on the waitlist. On success, out holds the new enrollment.
  Result Enroll(const std::string& student_id, const std::string& section_id,
                const std::string& term, const std::string& request_id,
                Enrollment& out);

  // Drops the student from the section, seat or waitlist. When a seat opens
  // up, the first student on the waitlist moves into it.
  Result Drop(const std::string& student_id, const std::string& section_id,
              const std::string& term, const std::string& request_id);

  // Fills out with the student's active enrollments for the term.
  Result GetSchedule(const std::string& student_id, const std::string& term,
                     const std::string& request_id, Schedule& out);

  // Fills out with the student ids on the section's waitlist, first in line
  // first.
  Result GetWaitlist(const std::string& section_id,
                     const std::string& request_id,
                     std::vector<std::string>& out);

  // Fills out with the catalog index of every section offered in the term.
  Result SectionsForTerm(const std::string& term, const std::string& request_id,
                         std::vector<int>& out);

  const Catalog& catalog() const { return catalog_; }
  const TermConfig& config() const { return config_; }

 private:
  Result Reject(const std::string& action, const std::string& request_id,
                const std::string& code, const std::string& message,
                const std::string& details);
  // True when the term is the configured term and now falls between the
  // open and close times, both included.
  bool IsRegistrationOpen(const std::string& term,
                          const std::string& now) const;
  int ActiveCredits(const std::string& student_id,
                    const std::string& term) const;
  int FindActiveEnrollment(const std::string& student_id,
                           const std::string& section_id) const;
  bool HasActiveCourse(const std::string& student_id,
                       const std::string& course_code,
                       const std::string& term) const;
  void SyncSeatCount(int section_index);
  void Save(const std::string& request_id);

  TermConfig config_;
  Catalog& catalog_;
  std::vector<Enrollment>& enrollments_;
  Clock& clock_;
  HoldChecker& holds_;
  CatalogStore& store_;
  Logger& logger_;
};

#endif  // SRC_CORE_REGISTRATION_SERVICE_H_
