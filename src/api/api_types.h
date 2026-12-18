#ifndef SRC_API_API_TYPES_H_
#define SRC_API_API_TYPES_H_

#include <map>
#include <string>
#include <vector>

class RegistrationService;

// One HTTP request, after the server has read it.
struct ApiRequest {
  std::string method;      // "GET" or "POST"
  std::string path;        // "/enroll"
  std::string request_id;  // "0001", "0002", ...
  std::map<std::string, std::string> params;

  // The value of a query or form parameter, or "" if it's missing.
  std::string Param(const std::string& name) const;

  bool HasParam(const std::string& name) const;
};

// What a handler sends back. body holds JSON.
struct ApiResponse {
  int status = 200;
  std::string body;
};

// Every route handler has this shape.
typedef void (*Handler)(RegistrationService& service, const ApiRequest& request,
                        ApiResponse& response);

// One row of the route table: GET /health goes to HandleHealth.
struct Route {
  const char* method;
  const char* path;
  Handler handler;
};

#endif  // SRC_API_API_TYPES_H_
