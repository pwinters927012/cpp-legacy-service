// The route table: method and path to handler.

#include "api/routes.h"

#include "api/handlers.h"

const std::vector<Route>& RouteTable() {
  static const std::vector<Route> kRoutes = {
      {"GET", "/health", HandleHealth},
      {"GET", "/courses", HandleCourses},
      {"GET", "/section", HandleSection},
      {"GET", "/schedule", HandleSchedule},
      {"POST", "/enroll", HandleEnroll},
      {"POST", "/drop", HandleDrop},
      {"GET", "/waitlist", HandleWaitlist},
  };
  return kRoutes;
}
