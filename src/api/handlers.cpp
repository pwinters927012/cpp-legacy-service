// Route handlers: turn each request into a call and the result into JSON.

#include "api/handlers.h"

#include <sstream>
#include <string>
#include <vector>

#include "api/json_output.h"
#include "core/catalog.h"
#include "core/enrollment.h"
#include "core/result.h"
#include "core/schedule.h"
#include "legacy_bridge/legacy_bridge.h"
#include "version.h"

// Turns the credits parameter into a number.
int ParseCredits(const std::string& text) { return std::stoi(text); }

void HandleHealth(RegistrationService& /*service*/,
                  const ApiRequest& /*request*/, ApiResponse& response) {
  std::ostringstream body;
  body << "{\"status\":\"ok\",\"version\":" << JsonString(kVersion) << "}";
  response.status = 200;
  response.body = body.str();
}

void HandleCourses(RegistrationService& service, const ApiRequest& request,
                   ApiResponse& response) {
  if (!RequireParam(request, "term", "2027SP", response)) {
    return;
  }
  std::string term = request.Param("term");
  std::vector<int> section_indexes;
  Result result =
      service.SectionsForTerm(term, request.request_id, section_indexes);
  if (!result.ok) {
    SendError(request, result, response);
    return;
  }

  // The credits filter is optional. Without it, every course is listed.
  std::string credits_text = request.Param("credits");
  bool filter_credits = !credits_text.empty();
  int credits = 0;
  if (filter_credits) {
    credits = ParseCredits(credits_text);
  }

  // List each course once, with its sections for the term under it.
  const Catalog& catalog = service.catalog();
  std::ostringstream body;
  body << "{\"term\":" << JsonString(term) << ",\"courses\":[";
  bool first_course = true;
  for (int c = 0; c < catalog.CourseCount(); ++c) {
    const Course& course = catalog.CourseAt(c);
    if (filter_credits && course.credits() != credits) {
      continue;
    }
    std::ostringstream sections;
    bool first_section = true;
    for (size_t s = 0; s < section_indexes.size(); ++s) {
      const Section& section = catalog.SectionAt(section_indexes.at(s));
      if (section.course_code() != course.code()) {
        continue;
      }
      if (!first_section) {
        sections << ",";
      }
      first_section = false;
      sections << "{\"id\":" << JsonString(section.id())
               << ",\"type\":" << JsonString(section.type())
               << ",\"days\":" << JsonString(section.days())
               << ",\"time\":" << JsonString(section.time())
               << ",\"instructor\":" << JsonString(section.instructor())
               << ",\"capacity\":" << section.capacity()
               << ",\"enrolled\":" << section.enrolled() << "}";
    }
    if (first_section) {
      continue;  // No sections this term.
    }
    if (!first_course) {
      body << ",";
    }
    first_course = false;
    body << "{\"code\":" << JsonString(course.code())
         << ",\"title\":" << JsonString(course.title())
         << ",\"credits\":" << course.credits() << ",\"prereqs\":[";
    for (size_t p = 0; p < course.prereqs().size(); ++p) {
      if (p > 0) {
        body << ",";
      }
      body << JsonString(course.prereqs().at(p));
    }
    body << "],\"sections\":[" << sections.str() << "]}";
  }
  body << "]}";
  response.status = 200;
  response.body = body.str();
}

void HandleSection(RegistrationService& service, const ApiRequest& request,
                   ApiResponse& response) {
  if (!RequireParam(request, "id", "30117", response)) {
    return;
  }
  std::string id = request.Param("id");

  // Seats and the waitlist come from the legacy module.
  int seats_left = LegacySeatsLeft(id);
  int waitlist_length = LegacyWaitlistLength(id);

  const Catalog& catalog = service.catalog();
  int index = catalog.FindSection(id);
  if (seats_left < 0 || index == -1) {
    SendError(request,
              MakeError("NOT_FOUND", "Section " + id + " wasn't found."),
              response);
    return;
  }
  const Section& section = catalog.SectionAt(index);
  std::string title;
  int course_index = catalog.FindCourse(section.course_code());
  if (course_index != -1) {
    title = catalog.CourseAt(course_index).title();
  }

  std::ostringstream body;
  body << "{\"id\":" << JsonString(section.id())
       << ",\"course\":" << JsonString(section.course_code())
       << ",\"title\":" << JsonString(title)
       << ",\"term\":" << JsonString(section.term())
       << ",\"type\":" << JsonString(section.type())
       << ",\"days\":" << JsonString(section.days())
       << ",\"time\":" << JsonString(section.time())
       << ",\"instructor\":" << JsonString(section.instructor())
       << ",\"capacity\":" << section.capacity()
       << ",\"seats_left\":" << seats_left
       << ",\"waitlist_length\":" << waitlist_length << "}";
  response.status = 200;
  response.body = body.str();
}

void HandleSchedule(RegistrationService& service, const ApiRequest& request,
                    ApiResponse& response) {
  if (!RequireParam(request, "student", "104233", response) ||
      !RequireParam(request, "term", "2027SP", response)) {
    return;
  }
  Schedule schedule;
  Result result =
      service.GetSchedule(request.Param("student"), request.Param("term"),
                          request.request_id, schedule);
  if (!result.ok) {
    SendError(request, result, response);
    return;
  }

  std::ostringstream body;
  body << "{\"student\":" << JsonString(schedule.student_id())
       << ",\"term\":" << JsonString(schedule.term())
       << ",\"credits\":" << schedule.TotalCredits() << ",\"enrollments\":[";
  for (size_t i = 0; i < schedule.items().size(); ++i) {
    const ScheduleItem& item = schedule.items().at(i);
    if (i > 0) {
      body << ",";
    }
    body << "{\"section\":" << JsonString(item.enrollment.section_id())
         << ",\"course\":" << JsonString(item.course_code)
         << ",\"title\":" << JsonString(item.title)
         << ",\"credits\":" << item.credits
         << ",\"status\":" << JsonString(item.enrollment.status())
         << ",\"timestamp\":" << JsonString(item.enrollment.timestamp()) << "}";
  }
  body << "]}";
  response.status = 200;
  response.body = body.str();
}

void HandleEnroll(RegistrationService& service, const ApiRequest& request,
                  ApiResponse& response) {
  if (!RequireParam(request, "student", "104233", response) ||
      !RequireParam(request, "section", "30117", response) ||
      !RequireParam(request, "term", "2027SP", response)) {
    return;
  }
  Enrollment enrollment;
  Result result =
      service.Enroll(request.Param("student"), request.Param("section"),
                     request.Param("term"), request.request_id, enrollment);
  if (!result.ok) {
    SendError(request, result, response);
    return;
  }

  std::ostringstream body;
  body << "{\"status\":" << JsonString(enrollment.status())
       << ",\"student\":" << JsonString(enrollment.student_id())
       << ",\"section\":" << JsonString(enrollment.section_id())
       << ",\"term\":" << JsonString(request.Param("term"))
       << ",\"message\":" << JsonString(result.message)
       << ",\"request_id\":" << JsonString(request.request_id) << "}";
  response.status = 200;
  response.body = body.str();
}

void HandleDrop(RegistrationService& service, const ApiRequest& request,
                ApiResponse& response) {
  if (!RequireParam(request, "student", "104233", response) ||
      !RequireParam(request, "section", "30117", response) ||
      !RequireParam(request, "term", "2027SP", response)) {
    return;
  }
  Result result =
      service.Drop(request.Param("student"), request.Param("section"),
                   request.Param("term"), request.request_id);
  if (!result.ok) {
    SendError(request, result, response);
    return;
  }

  std::ostringstream body;
  body << "{\"status\":" << JsonString(result.code)
       << ",\"student\":" << JsonString(request.Param("student"))
       << ",\"section\":" << JsonString(request.Param("section"))
       << ",\"term\":" << JsonString(request.Param("term"))
       << ",\"message\":" << JsonString(result.message)
       << ",\"request_id\":" << JsonString(request.request_id) << "}";
  response.status = 200;
  response.body = body.str();
}

void HandleWaitlist(RegistrationService& /*service*/, const ApiRequest& request,
                    ApiResponse& response) {
  if (!RequireParam(request, "section", "30142", response)) {
    return;
  }
  std::string section_id = request.Param("section");

  std::vector<std::string> student_ids;
  if (LegacyWaitlist(section_id, student_ids) < 0) {
    SendError(
        request,
        MakeError("NOT_FOUND", "Section " + section_id + " wasn't found."),
        response);
    return;
  }

  std::ostringstream body;
  body << "{\"section\":" << JsonString(section_id) << ",\"students\":[";
  for (size_t i = 0; i < student_ids.size(); ++i) {
    if (i > 0) {
      body << ",";
    }
    body << JsonString(student_ids.at(i));
  }
  body << "]}";
  response.status = 200;
  response.body = body.str();
}
