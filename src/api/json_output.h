// Small helpers the handlers use to build JSON by hand with ostringstream,
// and to turn a Result code into an HTTP status code.
#ifndef SRC_API_JSON_OUTPUT_H_
#define SRC_API_JSON_OUTPUT_H_

#include <string>

#include "api/api_types.h"
#include "core/result.h"

// Wraps text in double quotes and escapes characters JSON doesn't allow.
std::string JsonString(const std::string& text);

// The HTTP status code for a Result code, like 403 for "HOLD".
int StatusForCode(const std::string& code);

// Fills the response with an error body like
// {"error":"HOLD","message":"...","request_id":"0042"}.
void SendError(const ApiRequest& request, const Result& result,
               ApiResponse& response);

// Checks that a required parameter is there. When it's missing, fills the
// response with a 400 error and returns false.
bool RequireParam(const ApiRequest& request, const std::string& name,
                  const std::string& example, ApiResponse& response);

#endif  // SRC_API_JSON_OUTPUT_H_
