// Result: helpers that build a Result for success or failure.

#include "core/result.h"

Result MakeOk(const std::string& code, const std::string& message) {
  Result result;
  result.ok = true;
  result.code = code;
  result.message = message;
  return result;
}

Result MakeError(const std::string& code, const std::string& message) {
  Result result;
  result.ok = false;
  result.code = code;
  result.message = message;
  return result;
}
