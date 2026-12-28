// Tests for the HTTP API. Most tests send a request line straight to the
// server with HandleLine(), so they don't need the network. The last few
// start the server on a free port and send real HTTP requests with
// httplib::Client, the same way curl would.

#include <string>

#include "api/routes.h"
#include "api/server.h"
#include "core/enrollment.h"
#include "httplib.h"
#include "test_runner.h"
#include "test_world.h"
#include "version.h"

// True when text appears somewhere in body.
bool HasText(const std::string& body, const std::string& text) {
  return body.find(text) != std::string::npos;
}

TEST(HealthAnswersWithVersion) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /health");
  CHECK_EQ(response.status, 200);
  CHECK_EQ(response.body,
           std::string("{\"status\":\"ok\",\"version\":\"") + kVersion + "\"}");
}

TEST(RequestIdsCountUpFromOne) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  server.HandleLine("GET /health");
  CHECK_EQ(server.LastRequestId(), "0001");
  server.HandleLine("GET /health");
  CHECK_EQ(server.LastRequestId(), "0002");
}

TEST(CoursesListsSectionsForTheTerm) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /courses?term=2027SP");
  CHECK_EQ(response.status, 200);
  CHECK(HasText(response.body, "\"code\":\"COMP 152\""));
  CHECK(HasText(response.body, "\"id\":\"20002\""));
  CHECK(!HasText(response.body, "\"id\":\"20007\""));
}

TEST(CoursesCanFilterByCredits) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response =
      server.HandleLine("GET /courses?term=2027SP&credits=4");
  CHECK_EQ(response.status, 200);
  CHECK(HasText(response.body, "\"code\":\"COMP 152\""));
  CHECK(!HasText(response.body, "\"code\":\"COMP 151\""));
}

TEST(CoursesBadTermIs400) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /courses?term=spring");
  CHECK_EQ(response.status, 400);
  CHECK(HasText(response.body, "\"error\":\"BAD_TERM\""));
}

TEST(MissingParamIs400) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /courses");
  CHECK_EQ(response.status, 400);
  CHECK(HasText(response.body, "\"error\":\"MISSING_PARAM\""));
}

TEST(SectionShowsSeatsLeftAndWaitlist) {
  TestWorld world;
  world.AddEnrollment("300002", "20003", kStatusEnrolled);
  world.AddEnrollment("300001", "20003", kStatusWaitlisted);
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /section?id=20003");
  CHECK_EQ(response.status, 200);
  CHECK(HasText(response.body, "\"seats_left\":0"));
  CHECK(HasText(response.body, "\"waitlist_length\":1"));
}

TEST(UnknownSectionIs404) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine("GET /section?id=29999");
  CHECK_EQ(response.status, 404);
  CHECK(HasText(response.body, "\"error\":\"NOT_FOUND\""));
}

TEST(EnrollThenScheduleShowsIt) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse enroll = server.HandleLine(
      "POST /enroll?student=300002&section=20001&term=2027SP");
  CHECK_EQ(enroll.status, 200);
  CHECK(HasText(enroll.body, "\"status\":\"ENROLLED\""));
  CHECK(HasText(enroll.body, "\"request_id\":\"0001\""));

  ApiResponse schedule =
      server.HandleLine("GET /schedule?student=300002&term=2027SP");
  CHECK_EQ(schedule.status, 200);
  CHECK(HasText(schedule.body, "\"credits\":3"));
  CHECK(HasText(schedule.body, "\"section\":\"20001\""));
}

TEST(EnrollFullSectionWaitlists) {
  TestWorld world;
  world.AddEnrollment("300003", "20003", kStatusEnrolled);
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response = server.HandleLine(
      "POST /enroll?student=300002&section=20003&term=2027SP");
  CHECK_EQ(response.status, 200);
  CHECK(HasText(response.body, "\"status\":\"WAITLISTED\""));
}

TEST(EnrollErrorsMapToStatusCodes) {
  TestWorld world;
  world.holds.AddHold("300003");
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());

  ApiResponse bad_term =
      server.HandleLine("POST /enroll?student=300002&section=20001&term=27SP");
  CHECK_EQ(bad_term.status, 400);
  CHECK(HasText(bad_term.body, "\"error\":\"BAD_TERM\""));

  ApiResponse hold = server.HandleLine(
      "POST /enroll?student=300003&section=20001&term=2027SP");
  CHECK_EQ(hold.status, 403);
  CHECK(HasText(hold.body, "\"error\":\"HOLD\""));

  ApiResponse prereq = server.HandleLine(
      "POST /enroll?student=300002&section=20002&term=2027SP");
  CHECK_EQ(prereq.status, 409);
  CHECK(HasText(prereq.body, "\"error\":\"PREREQ\""));

  ApiResponse not_found = server.HandleLine(
      "POST /enroll?student=399999&section=20001&term=2027SP");
  CHECK_EQ(not_found.status, 404);
}

TEST(ErrorBodyCarriesTheRequestId) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  server.HandleLine("GET /health");
  ApiResponse response = server.HandleLine(
      "POST /enroll?student=300002&section=20002&term=2027SP");
  CHECK(HasText(response.body, "\"request_id\":\"0002\""));
  CHECK(HasText(response.body, "\"message\":"));
}

TEST(DropThenWaitlistMovesUp) {
  TestWorld world;
  world.AddEnrollment("300002", "20003", kStatusEnrolled);
  world.AddEnrollment("300001", "20003", kStatusWaitlisted);
  world.AddEnrollment("300003", "20003", kStatusWaitlisted);
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse drop =
      server.HandleLine("POST /drop?student=300002&section=20003&term=2027SP");
  CHECK_EQ(drop.status, 200);
  CHECK(HasText(drop.body, "\"status\":\"DROPPED\""));

  ApiResponse waitlist = server.HandleLine("GET /waitlist?section=20003");
  CHECK_EQ(waitlist.status, 200);
  CHECK_EQ(waitlist.body, "{\"section\":\"20003\",\"students\":[\"300003\"]}");
}

TEST(DropWhenNotEnrolledIs404) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  ApiResponse response =
      server.HandleLine("POST /drop?student=300002&section=20001&term=2027SP");
  CHECK_EQ(response.status, 404);
}

TEST(UnknownWaitlistIs404) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK_EQ(server.HandleLine("GET /waitlist?section=29999").status, 404);
}

TEST(UnknownPathIs404) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK_EQ(server.HandleLine("GET /nothing-here").status, 404);
}

TEST(WrongMethodIs405) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK_EQ(server.HandleLine("GET /enroll?student=300002").status, 405);
}

// --- Real HTTP on a free port ---

TEST(HttpHealthAndRequestIdHeader) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK(server.StartInBackground(0));
  CHECK(server.Port() > 0);

  httplib::Client client("127.0.0.1", server.Port());
  httplib::Result result = client.Get("/health");
  CHECK(result);
  if (result) {
    CHECK_EQ(result->status, 200);
    CHECK(HasText(result->body, "\"status\":\"ok\""));
    CHECK_EQ(result->get_header_value("X-Request-Id"), "0001");
    CHECK(
        HasText(result->get_header_value("Content-Type"), "application/json"));
  }
  server.Stop();
}

TEST(HttpEnrollWithFormBody) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK(server.StartInBackground(0));

  httplib::Client client("127.0.0.1", server.Port());
  httplib::Params params;
  params.emplace("student", "300002");
  params.emplace("section", "20001");
  params.emplace("term", "2027SP");
  httplib::Result result = client.Post("/enroll", params);
  CHECK(result);
  if (result) {
    CHECK_EQ(result->status, 200);
    CHECK(HasText(result->body, "\"status\":\"ENROLLED\""));
  }
  server.Stop();
}

TEST(HttpErrorStatusAndBody) {
  TestWorld world;
  RegistrationService service = world.MakeService();
  Server server(service, world.logger, RouteTable());
  CHECK(server.StartInBackground(0));

  httplib::Client client("127.0.0.1", server.Port());
  httplib::Result result = client.Get("/section?id=29999");
  CHECK(result);
  if (result) {
    CHECK_EQ(result->status, 404);
    CHECK(HasText(result->body, "\"error\":\"NOT_FOUND\""));
  }
  server.Stop();
}

TEST_MAIN()
