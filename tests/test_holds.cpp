// Tests for account holds: how a hold from the HoldChecker stops an
// enrollment, and what it doesn't stop.

#include <string>
#include <vector>

#include "core/enrollment.h"
#include "core/result.h"
#include "core/schedule.h"
#include "fakes/fake_hold_checker.h"
#include "test_runner.h"
#include "test_world.h"

TEST(FakeHoldCheckerReportsHolds) {
  FakeHoldChecker holds;
  CHECK(!holds.HasHold("300002"));
  CHECK_EQ(holds.Reason("300002"), "");
  holds.AddHold("300002", "TUITION_BALANCE");
  CHECK(holds.HasHold("300002"));
  CHECK_EQ(holds.Reason("300002"), "TUITION_BALANCE");
  CHECK(!holds.HasHold("300003"));
  holds.Clear();
  CHECK(!holds.HasHold("300002"));
}

TEST(StudentWithHoldCantEnroll) {
  TestWorld world;
  world.holds.AddHold("300002", "TUITION_BALANCE");
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("300002", "20001", kTerm, "0001", made);
  CHECK(!result.ok);
  CHECK_EQ(result.code, "HOLD");
  CHECK(world.enrollments.empty());
}

TEST(HoldMessageNamesTheStudent) {
  TestWorld world;
  world.holds.AddHold("300002", "TUITION_BALANCE");
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("300002", "20001", kTerm, "0001", made);
  CHECK(result.message.find("300002") != std::string::npos);
}

TEST(HoldReasonGoesInTheLog) {
  TestWorld world;
  world.holds.AddHold("300002", "LIBRARY_FINE");
  RegistrationService service = world.MakeService();
  Enrollment made;
  service.Enroll("300002", "20001", kTerm, "0007", made);
  CHECK(world.logger.Contains("LIBRARY_FINE"));
  CHECK(world.logger.Contains("req=0007"));
}

TEST(HoldIsCheckedBeforePrereqs) {
  TestWorld world;
  world.holds.AddHold("300002");
  RegistrationService service = world.MakeService();
  Enrollment made;
  // 300002 also lacks COMP 151, but the hold comes first.
  Result result = service.Enroll("300002", "20002", kTerm, "0001", made);
  CHECK_EQ(result.code, "HOLD");
}

TEST(HoldIsCheckedAfterTheSectionExists) {
  TestWorld world;
  world.holds.AddHold("300002");
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("300002", "29999", kTerm, "0001", made);
  CHECK_EQ(result.code, "NOT_FOUND");
}

TEST(HoldOnAnotherStudentDoesntMatter) {
  TestWorld world;
  world.holds.AddHold("300003");
  RegistrationService service = world.MakeService();
  Enrollment made;
  CHECK(service.Enroll("300002", "20001", kTerm, "0001", made).ok);
}

TEST(StudentWithHoldCanStillDrop) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);
  world.holds.AddHold("300002");
  RegistrationService service = world.MakeService();
  CHECK(service.Drop("300002", "20001", kTerm, "0001").ok);
}

TEST(StudentWithHoldCanStillSeeSchedule) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);
  world.holds.AddHold("300002");
  RegistrationService service = world.MakeService();
  Schedule schedule;
  CHECK(service.GetSchedule("300002", kTerm, "0001", schedule).ok);
  CHECK_EQ(schedule.items().size(), 1);
}

TEST(ClearedHoldLetsStudentEnroll) {
  TestWorld world;
  world.holds.AddHold("300002");
  RegistrationService service = world.MakeService();
  Enrollment made;
  CHECK_EQ(service.Enroll("300002", "20001", kTerm, "0001", made).code, "HOLD");
  world.holds.Clear();
  CHECK(service.Enroll("300002", "20001", kTerm, "0002", made).ok);
}

TEST_MAIN()
