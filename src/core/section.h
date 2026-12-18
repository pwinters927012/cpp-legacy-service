// One offering of a course in one term, like section 30117 of COMP 152
// in 2027SP. The type is a string for now ("LEC", "LAB" or "ONLINE").
#ifndef SRC_CORE_SECTION_H_
#define SRC_CORE_SECTION_H_

#include <string>

class Section {
 public:
  Section();
  Section(const std::string& id, const std::string& course_code,
          const std::string& term, const std::string& type, int capacity,
          int enrolled, const std::string& days, const std::string& time,
          const std::string& instructor);

  const std::string& id() const { return id_; }
  const std::string& course_code() const { return course_code_; }
  const std::string& term() const { return term_; }
  const std::string& type() const { return type_; }
  int capacity() const { return capacity_; }
  int enrolled() const { return enrolled_; }
  const std::string& days() const { return days_; }
  const std::string& time() const { return time_; }
  const std::string& instructor() const { return instructor_; }

  void set_enrolled(int enrolled) { enrolled_ = enrolled; }

 private:
  std::string id_;
  std::string course_code_;
  std::string term_;
  std::string type_;
  int capacity_;
  int enrolled_;
  std::string days_;
  std::string time_;
  std::string instructor_;
};

#endif  // SRC_CORE_SECTION_H_
