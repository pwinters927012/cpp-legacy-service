// Tests for Enrollment and Schedule, and for the schedule the service
// builds.

#include <string>

#include "core/enrollment.h"
#include "core/result.h"
#include "core/schedule.h"
#include "test_runner.h"
#include "test_world.h"

TEST(EnrollmentHoldsWhatItWasGiven) {
  Enrollment enrollment("300001", "20001", kStatusEnrolled,
                        "2027-01-11T08:00:00", "0007");
  CHECK_EQ(enrollment.student_id(), "300001");
  CHECK_EQ(enrollment.section_id(), "20001");
  CHECK_EQ(enrollment.status(), "ENROLLED");
  CHECK_EQ(enrollment.timestamp(), "2027-01-11T08:00:00");
  CHECK_EQ(enrollment.request_id(), "0007");
}

TEST(EnrolledAndWaitlistedAreActive) {
  Enrollment enrolled("300001", "20001", kStatusEnrolled, "", "");
  Enrollment waitlisted("300001", "20001", kStatusWaitlisted, "", "");
  Enrollment dropped("300001", "20001", kStatusDropped, "", "");
  CHECK(enrolled.IsActive());
  CHECK(waitlisted.IsActive());
  CHECK(!dropped.IsActive());
}

TEST(EnrollmentStatusCanChange) {
  Enrollment enrollment("300001", "20001", kStatusWaitlisted, "", "");
  enrollment.set_status(kStatusEnrolled);
  enrollment.set_timestamp("2027-01-12T10:00:00");
  enrollment.set_request_id("0003");
  CHECK_EQ(enrollment.status(), "ENROLLED");
  CHECK_EQ(enrollment.timestamp(), "2027-01-12T10:00:00");
  CHECK_EQ(enrollment.request_id(), "0003");
}

TEST(EmptyScheduleHasNoCredits) {
  Schedule schedule("300001", "2027SP");
  CHECK_EQ(schedule.student_id(), "300001");
  CHECK_EQ(schedule.term(), "2027SP");
  CHECK(schedule.items().empty());
  CHECK_EQ(schedule.TotalCredits(), 0);
}

TEST(ScheduleCountsOnlyEnrolledCredits) {
  Schedule schedule("300001", "2027SP");
  schedule.Add(Enrollment("300001", "20001", kStatusEnrolled, "", ""),
               "COMP 151", "Programming I", 3);
  schedule.Add(Enrollment("300001", "20003", kStatusEnrolled, "", ""),
               "MATH 120", "Calculus I", 4);
  schedule.Add(Enrollment("300001", "20004", kStatusWaitlisted, "", ""),
               "WRIT 100", "College Writing", 3);
  CHECK_EQ(schedule.items().size(), 3);
  CHECK_EQ(schedule.TotalCredits(), 7);
  CHECK_EQ(schedule.items().at(2).course_code, "WRIT 100");
  CHECK_EQ(schedule.items().at(2).title, "College Writing");
  CHECK_EQ(schedule.items().at(2).credits, 3);
}

TEST(ServiceScheduleListsActiveEnrollmentsForTheTerm) {
  TestWorld world;
  world.AddEnrollment("300001", "20001", kStatusEnrolled);
  world.AddEnrollment("300001", "20004", kStatusWaitlisted);
  world.AddEnrollment("300001", "20005", kStatusDropped);
  world.AddEnrollment("300001", "20007", kStatusEnrolled);
  world.AddEnrollment("300002", "20006", kStatusEnrolled);
  RegistrationService service = world.MakeService();

  Schedule schedule;
  Result result = service.GetSchedule("300001", kTerm, "0001", schedule);
  CHECK(result.ok);
  CHECK_EQ(schedule.items().size(), 2);
  CHECK_EQ(schedule.TotalCredits(), 3);
  CHECK_EQ(schedule.items().at(0).course_code, "COMP 151");
  CHECK_EQ(schedule.items().at(0).title, "Programming I");
  CHECK_EQ(schedule.items().at(1).enrollment.status(), "WAITLISTED");
}

TEST(ServiceScheduleForStudentWithNothingIsEmpty) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Schedule schedule;
  Result result = service.GetSchedule("300003", kTerm, "0001", schedule);
  CHECK(result.ok);
  CHECK(schedule.items().empty());
  CHECK_EQ(schedule.TotalCredits(), 0);
}

TEST(ServiceScheduleUnknownStudentIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Schedule schedule;
  Result result = service.GetSchedule("399999", kTerm, "0001", schedule);
  CHECK(!result.ok);
  CHECK_EQ(result.code, "NOT_FOUND");
}

TEST(ServiceScheduleShowsNewEnrollment) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  CHECK(service.Enroll("300002", "20003", kTerm, "0001", made).ok);
  Schedule schedule;
  CHECK(service.GetSchedule("300002", kTerm, "0002", schedule).ok);
  CHECK_EQ(schedule.items().size(), 1);
  CHECK_EQ(schedule.TotalCredits(), 4);
}

TEST_MAIN()
