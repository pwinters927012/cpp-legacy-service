// One handler function per route. Each one reads the request parameters,
// calls RegistrationService (or, on the older routes, the legacy module),
// and writes a JSON body and status code into the response.
#ifndef SRC_API_HANDLERS_H_
#define SRC_API_HANDLERS_H_

#include "api/api_types.h"
#include "core/registration_service.h"

// GET /health
void HandleHealth(RegistrationService& service, const ApiRequest& request,
                  ApiResponse& response);

// GET /courses?term=2027SP, with an optional credits=4
void HandleCourses(RegistrationService& service, const ApiRequest& request,
                   ApiResponse& response);

// GET /section?id=30117 (older route, goes through the legacy module)
void HandleSection(RegistrationService& service, const ApiRequest& request,
                   ApiResponse& response);

// GET /schedule?student=104233&term=2027SP
void HandleSchedule(RegistrationService& service, const ApiRequest& request,
                    ApiResponse& response);

// POST /enroll with student, section and term
void HandleEnroll(RegistrationService& service, const ApiRequest& request,
                  ApiResponse& response);

// POST /drop with student, section and term
void HandleDrop(RegistrationService& service, const ApiRequest& request,
                ApiResponse& response);

// GET /waitlist?section=30142 (older route, goes through the legacy module)
void HandleWaitlist(RegistrationService& service, const ApiRequest& request,
                    ApiResponse& response);

#endif  // SRC_API_HANDLERS_H_
