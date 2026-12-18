// Tests for RegistrationService: the enroll rules in order, the waitlist,
// and drops. Every test uses TestWorld (see test_world.h), so nothing here
// reads data/ or the real clock.

#include <string>
#include <vector>

#include "core/enrollment.h"
#include "core/result.h"
#include "test_runner.h"
#include "test_world.h"

// Enrolls a student and returns the Result. Most tests don't need the
// enrollment itself.
Result EnrollStudent(RegistrationService& service,
                     const std::string& student_id,
                     const std::string& section_id) {
  Enrollment made;
  return service.Enroll(student_id, section_id, kTerm, "0001", made);
}

// Fills a section's seats and then its waitlist with extra students.
void FillSection(TestWorld& world, const std::string& section_id, int seats,
                 int waitlisted) {
  int next = 10;
  for (int i = 0; i < seats; ++i) {
    world.AddEnrollment(TestWorld::ExtraStudent(next), section_id,
                        kStatusEnrolled);
    ++next;
  }
  for (int i = 0; i < waitlisted; ++i) {
    world.AddEnrollment(TestWorld::ExtraStudent(next), section_id,
                        kStatusWaitlisted);
    ++next;
  }
}

// --- Rule 1: term format ---

TEST(BadTermFormatIsRejected) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result =
      service.Enroll("300002", "20001", "Spring 2027", "0001", made);
  CHECK(!result.ok);
  CHECK_EQ(result.code, "BAD_TERM");
}

TEST(BadTermBeatsUnknownStudent) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("399999", "20001", "27SP", "0001", made);
  CHECK_EQ(result.code, "BAD_TERM");
}

// --- Rule 2: registration window ---

TEST(OtherTermIsClosed) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("300002", "20007", "2026FA", "0001", made);
  CHECK(!result.ok);
  CHECK_EQ(result.code, "CLOSED");
}

TEST(BeforeWindowOpensIsClosed) {
  TestWorld world;
  world.clock.SetTime("2026-11-02T06:59:59");
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "20001").code, "CLOSED");
}

TEST(WindowOpenTimeCounts) {
  TestWorld world;
  world.clock.SetTime("2026-11-02T07:00:00");
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
}

TEST(WindowCloseTimeCounts) {
  TestWorld world;
  world.clock.SetTime("2027-05-14T17:00:00");
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
}

TEST(AfterWindowClosesIsClosed) {
  TestWorld world;
  world.clock.SetTime("2027-05-14T17:00:01");
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "20001").code, "CLOSED");
}

// --- Rules 3 and 4: student and section exist ---

TEST(UnknownStudentIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "399999", "20001");
  CHECK(!result.ok);
  CHECK_EQ(result.code, "NOT_FOUND");
}

TEST(UnknownSectionIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "29999").code, "NOT_FOUND");
}

TEST(SectionFromAnotherTermIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "20007").code, "NOT_FOUND");
}

// --- Rule 6: prerequisites ---

TEST(MissingPrereqIsRejected) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "300002", "20002");
  CHECK(!result.ok);
  CHECK_EQ(result.code, "PREREQ");
}

TEST(FinishedPrereqLetsStudentIn) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "300001", "20002");
  CHECK(result.ok);
  CHECK_EQ(result.code, "ENROLLED");
}

// --- Rule 7: duplicates ---

TEST(SameSectionTwiceIsDuplicate) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  CHECK_EQ(EnrollStudent(service, "300002", "20001").code, "DUPLICATE");
}

TEST(SameCourseOtherSectionIsDuplicate) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  CHECK_EQ(EnrollStudent(service, "300002", "20008").code, "DUPLICATE");
}

TEST(WaitlistedCourseCountsAsDuplicate) {
  TestWorld world;
  world.AddEnrollment("300002", "20004", kStatusWaitlisted);
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "20004").code, "DUPLICATE");
}

TEST(DroppedCourseCanBeTakenAgain) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusDropped);
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
}

// --- Rule 8: credit limit ---

TEST(CreditsUpToTheLimitAreAllowed) {
  TestWorld world;
  world.config.max_credits = 7;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);  // 3 credits
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20003").ok);  // 4 more, total 7
}

TEST(CreditsOverTheLimitAreRejected) {
  TestWorld world;
  world.config.max_credits = 6;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);  // 3 credits
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "300002", "20003");  // 4 more
  CHECK(!result.ok);
  CHECK_EQ(result.code, "CREDITS");
}

// 300001 has finished COMP 151, so COMP 152 is open to them.
void AddFourteenCredits(TestWorld& world) {
  world.AddEnrollment("300001", "20003", kStatusEnrolled);  // MATH 120, 4
  world.AddEnrollment("300001", "20004", kStatusEnrolled);  // WRIT 100, 3
  world.AddEnrollment("300001", "20005", kStatusEnrolled);  // HIST 101, 3
  world.AddEnrollment("300001", "20006", kStatusEnrolled);  // BIOL 110, 4
}

TEST(EighteenCreditsIsAllowedByDefault) {
  TestWorld world;
  AddFourteenCredits(world);
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300001", "20002").ok);  // 4 more, total 18
}

TEST(GoingOverEighteenIsRejectedByDefault) {
  TestWorld world;
  AddFourteenCredits(world);
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300001", "20001").ok);  // 3 more, total 17
  CHECK_EQ(EnrollStudent(service, "300001", "20002").code, "CREDITS");  // 21
}

TEST(WaitlistedCreditsCountTowardTheLimit) {
  TestWorld world;
  world.config.max_credits = 6;
  world.AddEnrollment("300002", "20001", kStatusWaitlisted);  // 3 credits
  RegistrationService service = world.MakeService();
  CHECK_EQ(EnrollStudent(service, "300002", "20003").code, "CREDITS");
}

TEST(DroppedCreditsDontCount) {
  TestWorld world;
  world.config.max_credits = 4;
  world.AddEnrollment("300002", "20001", kStatusDropped);  // 3 credits
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20003").ok);  // 4 credits
}

TEST(OtherTermCreditsDontCount) {
  TestWorld world;
  world.config.max_credits = 4;
  world.AddEnrollment("300002", "20007", kStatusEnrolled);  // 2026FA
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20003").ok);
}

// --- Rule 9: seats and the waitlist ---

TEST(OpenSeatEnrolls) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  Result result = service.Enroll("300002", "20001", kTerm, "0042", made);
  CHECK(result.ok);
  CHECK_EQ(result.code, "ENROLLED");
  CHECK_EQ(made.student_id(), "300002");
  CHECK_EQ(made.section_id(), "20001");
  CHECK_EQ(made.status(), "ENROLLED");
  CHECK_EQ(made.timestamp(), kOpenTime);
  CHECK_EQ(made.request_id(), "0042");
}

TEST(EnrollTakesASeat) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  int index = service.catalog().FindSection("20001");
  CHECK_EQ(service.catalog().SectionAt(index).enrolled(), 1);
}

TEST(SeatCountsComeFromExistingEnrollments) {
  TestWorld world;
  FillSection(world, "20001", 12, 0);
  world.AddEnrollment("300003", "20001", kStatusDropped);
  RegistrationService service = world.MakeService();
  int index = service.catalog().FindSection("20001");
  CHECK_EQ(service.catalog().SectionAt(index).enrolled(), 12);
}

TEST(FullSectionWaitlists) {
  TestWorld world;
  FillSection(world, "20003", 1, 0);
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "300002", "20003");
  CHECK(result.ok);
  CHECK_EQ(result.code, "WAITLISTED");
}

TEST(WaitlistIsFirstComeFirstServed) {
  TestWorld world;
  FillSection(world, "20003", 1, 0);
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20003").ok);
  CHECK(EnrollStudent(service, "300001", "20003").ok);
  std::vector<std::string> waitlist;
  CHECK(service.GetWaitlist("20003", "0003", waitlist).ok);
  CHECK_EQ(waitlist.size(), 2);
  CHECK_EQ(waitlist.at(0), "300002");
  CHECK_EQ(waitlist.at(1), "300001");
}

TEST(WaitlistLoadsInFileOrder) {
  TestWorld world;
  FillSection(world, "20003", 1, 3);
  RegistrationService service = world.MakeService();
  std::vector<std::string> waitlist;
  CHECK(service.GetWaitlist("20003", "0001", waitlist).ok);
  CHECK_EQ(waitlist.size(), 3);
  CHECK_EQ(waitlist.at(0), TestWorld::ExtraStudent(11));
  CHECK_EQ(waitlist.at(2), TestWorld::ExtraStudent(13));
}

TEST(EmptyWaitlistIsOk) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  std::vector<std::string> waitlist;
  CHECK(service.GetWaitlist("20001", "0001", waitlist).ok);
  CHECK(waitlist.empty());
}

TEST(UnknownSectionWaitlistIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  std::vector<std::string> waitlist;
  CHECK_EQ(service.GetWaitlist("29999", "0001", waitlist).code, "NOT_FOUND");
}

TEST(FullWaitlistIsFull) {
  TestWorld world;
  FillSection(world, "20003", 1, 30);
  RegistrationService service = world.MakeService();
  Result result = EnrollStudent(service, "300002", "20003");
  CHECK(!result.ok);
  CHECK_EQ(result.code, "FULL");
}

// --- Drops ---

TEST(DropFreesTheSeat) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);
  RegistrationService service = world.MakeService();
  Result result = service.Drop("300002", "20001", kTerm, "0001");
  CHECK(result.ok);
  CHECK_EQ(result.code, "DROPPED");
  int index = service.catalog().FindSection("20001");
  CHECK_EQ(service.catalog().SectionAt(index).enrolled(), 0);
  CHECK_EQ(world.enrollments.at(0).status(), "DROPPED");
  CHECK_EQ(world.enrollments.at(0).request_id(), "0001");
}

TEST(DropPromotesFirstOnWaitlist) {
  TestWorld world;
  world.AddEnrollment("300002", "20003", kStatusEnrolled);
  world.AddEnrollment("300001", "20003", kStatusWaitlisted);
  world.AddEnrollment("300003", "20003", kStatusWaitlisted);
  RegistrationService service = world.MakeService();
  CHECK(service.Drop("300002", "20003", kTerm, "0001").ok);
  CHECK_EQ(world.enrollments.at(1).status(), "ENROLLED");
  CHECK_EQ(world.enrollments.at(2).status(), "WAITLISTED");
  std::vector<std::string> waitlist;
  CHECK(service.GetWaitlist("20003", "0002", waitlist).ok);
  CHECK_EQ(waitlist.size(), 1);
  CHECK_EQ(waitlist.at(0), "300003");
  int index = service.catalog().FindSection("20003");
  CHECK_EQ(service.catalog().SectionAt(index).enrolled(), 1);
}

TEST(DropFromWaitlistLeavesSeatsAlone) {
  TestWorld world;
  world.AddEnrollment("300002", "20003", kStatusEnrolled);
  world.AddEnrollment("300001", "20003", kStatusWaitlisted);
  world.AddEnrollment("300003", "20003", kStatusWaitlisted);
  RegistrationService service = world.MakeService();
  CHECK(service.Drop("300001", "20003", kTerm, "0001").ok);
  CHECK_EQ(world.enrollments.at(0).status(), "ENROLLED");
  std::vector<std::string> waitlist;
  CHECK(service.GetWaitlist("20003", "0002", waitlist).ok);
  CHECK_EQ(waitlist.size(), 1);
  CHECK_EQ(waitlist.at(0), "300003");
}

TEST(DropWhenNotEnrolledIsNotFound) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK_EQ(service.Drop("300002", "20001", kTerm, "0001").code, "NOT_FOUND");
}

TEST(DropTwiceIsNotFound) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);
  RegistrationService service = world.MakeService();
  CHECK(service.Drop("300002", "20001", kTerm, "0001").ok);
  CHECK_EQ(service.Drop("300002", "20001", kTerm, "0002").code, "NOT_FOUND");
}

TEST(DropWrongTermIsNotFound) {
  TestWorld world;
  world.AddEnrollment("300002", "20001", kStatusEnrolled);
  RegistrationService service = world.MakeService();
  CHECK_EQ(service.Drop("300002", "20001", "2026FA", "0001").code, "NOT_FOUND");
}

TEST(EnrollAfterDropWorks) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  CHECK(service.Drop("300002", "20001", kTerm, "0002").ok);
  CHECK(EnrollStudent(service, "300002", "20001").ok);
}

// --- Saving and logging ---

TEST(EnrollSavesEnrollments) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  CHECK_EQ(world.store.SaveCount(), 1);
  CHECK_EQ(world.store.Saved().size(), 1);
  CHECK_EQ(world.store.Saved().at(0).student_id(), "300002");
}

TEST(RejectedEnrollDoesntSave) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  CHECK(!EnrollStudent(service, "300002", "20002").ok);
  CHECK_EQ(world.store.SaveCount(), 0);
  CHECK(world.enrollments.empty());
}

TEST(SaveFailureIsLoggedAsError) {
  TestWorld world;
  world.store.SetFailSave(true);
  RegistrationService service = world.MakeService();
  CHECK(EnrollStudent(service, "300002", "20001").ok);
  CHECK(world.logger.Contains("ERROR"));
}

TEST(RejectionIsLoggedWithCodeAndRequestId) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  service.Enroll("300002", "20002", kTerm, "0042", made);
  CHECK(world.logger.Contains("req=0042"));
  CHECK(world.logger.Contains("code=PREREQ"));
  CHECK(world.logger.Contains("student=300002"));
}

TEST(SuccessIsLoggedWithStatus) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Enrollment made;
  service.Enroll("300002", "20001", kTerm, "0042", made);
  CHECK(world.logger.Contains("status=ENROLLED"));
}

TEST(SectionsForTermListsOnlyThatTerm) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  std::vector<int> sections;
  CHECK(service.SectionsForTerm(kTerm, "0001", sections).ok);
  CHECK_EQ(sections.size(), 7);
  CHECK_EQ(service.SectionsForTerm("fall", "0002", sections).code, "BAD_TERM");
}

TEST_MAIN()
