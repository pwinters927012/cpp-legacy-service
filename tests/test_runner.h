// A small test runner for this project. No outside test framework.
//
// How to write a test file:
//
//   #include "test_runner.h"
//
//   TEST(addsTwoNumbers) {
//     CHECK_EQ(2 + 2, 4);
//     CHECK(1 < 2);
//   }
//
//   TEST_MAIN()
//
// Each TEST registers itself before main() runs. TEST_MAIN() runs every
// test in the file, prints one line per failed check, prints a summary,
// and returns a nonzero exit code if anything failed, so ctest marks the
// test executable as failed.
//
// You don't need to understand how this file works to write tests with it.

#ifndef TESTS_TEST_RUNNER_H_
#define TESTS_TEST_RUNNER_H_

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace test_runner {

using TestFunction = void (*)();

struct TestCase {
  const char* name;
  TestFunction function;
};

inline std::vector<TestCase>& AllTests() {
  static std::vector<TestCase> tests;
  return tests;
}

inline int& FailedChecks() {
  static int failed = 0;
  return failed;
}

inline int& PassedChecks() {
  static int passed = 0;
  return passed;
}

inline const char*& CurrentTest() {
  static const char* name = "";
  return name;
}

class Registrar {
 public:
  Registrar(const char* name, TestFunction function) {
    AllTests().push_back(TestCase{name, function});
  }
};

inline void ReportFailure(const char* file, int line,
                          const std::string& message) {
  ++FailedChecks();
  std::cout << "  FAIL " << CurrentTest() << " (" << file << ":" << line
            << "): " << message << "\n";
}

template <typename A, typename B>
void CheckEqual(const A& actual, const B& expected, const char* actual_text,
                const char* expected_text, const char* file, int line) {
  bool equal;
  if constexpr (std::is_integral_v<A> && std::is_integral_v<B>) {
    // Compare whole numbers as long long so CHECK_EQ(v.size(), 3)
    // doesn't trigger a signed/unsigned warning.
    equal = static_cast<long long>(actual) == static_cast<long long>(expected);
  } else {
    equal = (actual == expected);
  }
  if (equal) {
    ++PassedChecks();
    return;
  }
  std::ostringstream message;
  message << actual_text << " == " << expected_text << "\n"
          << "         got:      " << actual << "\n"
          << "         expected: " << expected;
  ReportFailure(file, line, message.str());
}

inline int RunAll() {
  int failed_tests = 0;
  for (const TestCase& test : AllTests()) {
    CurrentTest() = test.name;
    int failed_before = FailedChecks();
    test.function();
    if (FailedChecks() != failed_before) {
      ++failed_tests;
    }
  }
  int total = static_cast<int>(AllTests().size());
  std::cout << (total - failed_tests) << " of " << total << " tests passed ("
            << PassedChecks() << " checks passed, " << FailedChecks()
            << " failed)\n";
  return failed_tests == 0 ? 0 : 1;
}

}  // namespace test_runner

// TEST(name) { ... } defines a test function and registers it.
#define TEST(name)                                             \
  static void name();                                          \
  static test_runner::Registrar name##_registrar(#name, name); \
  static void name()

// CHECK(condition) fails the current test if condition is false.
#define CHECK(condition)                                             \
  do {                                                               \
    if (condition) {                                                 \
      ++test_runner::PassedChecks();                                 \
    } else {                                                         \
      test_runner::ReportFailure(__FILE__, __LINE__,                 \
                                 "CHECK(" #condition ") was false"); \
    }                                                                \
  } while (false)

// CHECK_EQ(actual, expected) fails the current test and prints both
// values if they aren't equal.
#define CHECK_EQ(actual, expected)                                            \
  test_runner::CheckEqual((actual), (expected), #actual, #expected, __FILE__, \
                          __LINE__)

// TEST_MAIN() goes once at the bottom of each test file.
#define TEST_MAIN() \
  int main() { return test_runner::RunAll(); }

#endif  // TESTS_TEST_RUNNER_H_
