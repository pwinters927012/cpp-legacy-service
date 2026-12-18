// JSON helpers and the Result code to HTTP status mapping.

#include "api/json_output.h"

#include <iomanip>
#include <sstream>

std::string JsonString(const std::string& text) {
  std::ostringstream out;
  out << '"';
  for (size_t i = 0; i < text.size(); ++i) {
    char c = text.at(i);
    if (c == '"') {
      out << "\\\"";
    } else if (c == '\\') {
      out << "\\\\";
    } else if (c == '\n') {
      out << "\\n";
    } else if (c == '\r') {
      out << "\\r";
    } else if (c == '\t') {
      out << "\\t";
    } else if (c >= 0 && c < 0x20) {
      out << "\\u" << std::hex << std::setw(4) << std::setfill('0')
          << static_cast<int>(c) << std::dec;
    } else {
      out << c;
    }
  }
  out << '"';
  return out.str();
}

int StatusForCode(const std::string& code) {
  if (code == "BAD_TERM" || code == "MISSING_PARAM") {
    return 400;
  }
  if (code == "HOLD") {
    return 403;
  }
  if (code == "NOT_FOUND") {
    return 404;
  }
  if (code == "PREREQ" || code == "FULL" || code == "CLOSED" ||
      code == "CREDITS" || code == "DUPLICATE") {
    return 409;
  }
  return 500;
}

void SendError(const ApiRequest& request, const Result& result,
               ApiResponse& response) {
  std::string code = result.code;
  if (StatusForCode(code) == 500) {
    code = "INTERNAL";
  }
  std::ostringstream body;
  body << "{\"error\":" << JsonString(code)
       << ",\"message\":" << JsonString(result.message)
       << ",\"request_id\":" << JsonString(request.request_id) << "}";
  response.status = StatusForCode(code);
  response.body = body.str();
}

bool RequireParam(const ApiRequest& request, const std::string& name,
                  const std::string& example, ApiResponse& response) {
  if (!request.Param(name).empty()) {
    return true;
  }
  SendError(request,
            MakeError("MISSING_PARAM", "Add the " + name + " parameter, like " +
                                           name + "=" + example + "."),
            response);
  return false;
}
