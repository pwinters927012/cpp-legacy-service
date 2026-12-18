// TestWorld sets up a small, made-up catalog and the fake versions of
// every outside dependency, so registration tests don't touch data/ or the
// real clock. Each test makes its own TestWorld, changes what it needs,
// then calls MakeService().
//
// The catalog, all in term 2027SP unless noted:
//
//   Courses      Credits  Prereqs
//   COMP 151     3        none
//   COMP 152     4        COMP 151
//   MATH 120     4        none
//   WRIT 100     3        none
//   HIST 101     3        none
//   BIOL 110     4        none
//
//   Section  Course    Capacity  Notes
//   20001    COMP 151  30
//   20002    COMP 152  2
//   20003    MATH 120  1         one seat
//   20004    WRIT 100  30
//   20005    HIST 101  30
//   20006    BIOL 110  30
//   20007    COMP 151  30        2026FA, a different term
//   20008    COMP 151  30        a second COMP 151 section
//
//   Student  Finished
//   300001   COMP 151
//   300002   nothing
//   300003   nothing
//   300010 to 300049: extra students for filling seats and waitlists

#ifndef TESTS_TEST_WORLD_H_
#define TESTS_TEST_WORLD_H_

#include <string>
#include <vector>

#include "core/catalog.h"
#include "core/enrollment.h"
#include "core/registration_service.h"
#include "core/term_config.h"
#include "fakes/fake_catalog_store.h"
#include "fakes/fake_clock.h"
#include "fakes/fake_hold_checker.h"
#include "fakes/fake_logger.h"

const char kTerm[] = "2027SP";
const char kOpenTime[] = "2027-01-11T08:00:00";

class TestWorld {
 public:
  TestWorld() : clock(kOpenTime, 0) {
    config.term = kTerm;
    config.registration_opens = "2026-11-02T07:00:00";
    config.registration_closes = "2027-05-14T17:00:00";
    config.max_credits = 18;

    std::vector<std::string> none;
    std::vector<std::string> needs_151;
    needs_151.push_back("COMP 151");
    catalog.AddCourse(Course("COMP 151", "Programming I", 3, none));
    catalog.AddCourse(Course("COMP 152", "Programming II", 4, needs_151));
    catalog.AddCourse(Course("MATH 120", "Calculus I", 4, none));
    catalog.AddCourse(Course("WRIT 100", "College Writing", 3, none));
    catalog.AddCourse(Course("HIST 101", "World History", 3, none));
    catalog.AddCourse(Course("BIOL 110", "Biology I", 4, none));

    AddSection("20001", "COMP 151", kTerm, 30);
    AddSection("20002", "COMP 152", kTerm, 2);
    AddSection("20003", "MATH 120", kTerm, 1);
    AddSection("20004", "WRIT 100", kTerm, 30);
    AddSection("20005", "HIST 101", kTerm, 30);
    AddSection("20006", "BIOL 110", kTerm, 30);
    AddSection("20007", "COMP 151", "2026FA", 30);
    AddSection("20008", "COMP 151", kTerm, 30);

    Student finished_151("300001", "Avery Quill", "2029");
    finished_151.AddCompleted("COMP 151");
    catalog.AddStudent(finished_151);
    catalog.AddStudent(Student("300002", "Blake Torrin", "2030"));
    catalog.AddStudent(Student("300003", "Casey Morrow", "2030"));
    for (int i = 10; i < 50; ++i) {
      catalog.AddStudent(Student(ExtraStudent(i), "Extra Student", "2030"));
    }
  }

  // Id of one of the extra students, 300010 to 300049.
  static std::string ExtraStudent(int number) {
    return "3000" + std::to_string(number);
  }

  // Adds an enrollment that exists before the service starts, as if it
  // came from enrollments.csv.
  void AddEnrollment(const std::string& student_id,
                     const std::string& section_id, const std::string& status) {
    enrollments.push_back(
        Enrollment(student_id, section_id, status, "2026-12-01T09:00:00", ""));
  }

  // Builds the service from everything above. Make one per test: it
  // resets the legacy tables.
  RegistrationService MakeService() {
    return RegistrationService(config, catalog, enrollments, clock, holds,
                               store, logger);
  }

  TermConfig config;
  Catalog catalog;
  std::vector<Enrollment> enrollments;
  FakeClock clock;
  FakeHoldChecker holds;
  FakeCatalogStore store;
  FakeLogger logger;

 private:
  void AddSection(const std::string& id, const std::string& course_code,
                  const std::string& term, int capacity) {
    catalog.AddSection(Section(id, course_code, term, "LEC", capacity, 0, "MWF",
                               "09:00", "Staff"));
  }
};

#endif  // TESTS_TEST_WORLD_H_
