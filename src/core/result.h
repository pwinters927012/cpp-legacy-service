// Result is what every RegistrationService operation hands back.
// ok tells you if it worked. code is a short word like "HOLD" or "FULL"
// that the API layer turns into a status code, and message is a sentence
// a person can read.
#ifndef SRC_CORE_RESULT_H_
#define SRC_CORE_RESULT_H_

#include <string>

struct Result {
  bool ok;
  std::string code;
  std::string message;
};

// Builds a Result for an operation that worked.
Result MakeOk(const std::string& code, const std::string& message);

// Builds a Result for an operation that didn't work.
Result MakeError(const std::string& code, const std::string& message);

#endif  // SRC_CORE_RESULT_H_
