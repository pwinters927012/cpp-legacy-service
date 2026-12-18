// The catalog holds every course, section and student the service knows
// about. The find functions return an index you pass to course(),
// section() or student(), or -1 when nothing matches. They search the
// whole list from the front each time.
#ifndef SRC_CORE_CATALOG_H_
#define SRC_CORE_CATALOG_H_

#include <string>
#include <vector>

#include "core/course.h"
#include "core/section.h"
#include "core/student.h"

class Catalog {
 public:
  void AddCourse(const Course& course);
  void AddSection(const Section& section);
  void AddStudent(const Student& student);

  int FindCourse(const std::string& code) const;
  int FindSection(const std::string& id) const;
  int FindStudent(const std::string& id) const;

  const Course& CourseAt(int index) const;
  const Section& SectionAt(int index) const;
  Section& SectionAt(int index);
  const Student& StudentAt(int index) const;
  Student& StudentAt(int index);

  int CourseCount() const;
  int SectionCount() const;
  int StudentCount() const;

  // Indexes of every section offered in the term, in file order.
  std::vector<int> SectionsForTerm(const std::string& term) const;

 private:
  std::vector<Course> courses_;
  std::vector<Section> sections_;
  std::vector<Student> students_;
};

#endif  // SRC_CORE_CATALOG_H_
