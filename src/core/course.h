// A course in the catalog, like "COMP 152". A course can have many
// sections in a term.
#ifndef SRC_CORE_COURSE_H_
#define SRC_CORE_COURSE_H_

#include <string>
#include <vector>

class Course {
 public:
  Course();
  Course(const std::string& code, const std::string& title, int credits,
         const std::vector<std::string>& prereqs);

  const std::string& code() const { return code_; }
  const std::string& title() const { return title_; }
  int credits() const { return credits_; }

  // Course codes a student must finish before taking this course.
  const std::vector<std::string>& prereqs() const { return prereqs_; }

 private:
  std::string code_;
  std::string title_;
  int credits_;
  std::vector<std::string> prereqs_;
};

#endif  // SRC_CORE_COURSE_H_
