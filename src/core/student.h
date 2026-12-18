// A student and the courses they've finished. Completed courses come from
// transcripts.csv, and only passing grades count.
#ifndef SRC_CORE_STUDENT_H_
#define SRC_CORE_STUDENT_H_

#include <string>
#include <vector>

class Student {
 public:
  Student();
  Student(const std::string& id, const std::string& name,
          const std::string& class_year);

  const std::string& id() const { return id_; }
  const std::string& name() const { return name_; }
  const std::string& class_year() const { return class_year_; }
  const std::vector<std::string>& completed() const { return completed_; }

  // Adds a course to the completed list.
  void AddCompleted(const std::string& course_code);

  // Reads one transcript line. Adds the course when the grade passes.
  void RecordGrade(const std::string& course_code, const std::string& grade);

  bool HasCompleted(const std::string& course_code) const;

 private:
  std::string id_;
  std::string name_;
  std::string class_year_;
  std::vector<std::string> completed_;
};

// True for A through D (with + or -) and P. False for F, W, I and anything
// else.
bool IsPassingGrade(const std::string& grade);

#endif  // SRC_CORE_STUDENT_H_
