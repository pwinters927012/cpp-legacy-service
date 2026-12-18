#ifndef SRC_FAKES_FAKE_CATALOG_STORE_H_
#define SRC_FAKES_FAKE_CATALOG_STORE_H_

#include <vector>

#include "core/catalog.h"
#include "core/course.h"
#include "core/enrollment.h"
#include "core/section.h"
#include "core/student.h"
#include "interfaces/catalog_store.h"

// A catalog store for tests. Add the data you want first; Load() and
// LoadEnrollments() hand it over. SaveEnrollments() keeps a copy in memory.
class FakeCatalogStore : public CatalogStore {
 public:
  bool Load(Catalog& catalog) override;
  bool LoadEnrollments(std::vector<Enrollment>& enrollments) override;
  bool SaveEnrollments(const std::vector<Enrollment>& enrollments) override;

  void AddCourse(const Course& course) { courses_.push_back(course); }
  void AddSection(const Section& section) { sections_.push_back(section); }
  void AddStudent(const Student& student) { students_.push_back(student); }
  void AddEnrollment(const Enrollment& enrollment) {
    enrollments_.push_back(enrollment);
  }

  void SetFailLoad(bool fail) { fail_load_ = fail; }
  void SetFailSave(bool fail) { fail_save_ = fail; }

  // The list from the last successful SaveEnrollments() call.
  const std::vector<Enrollment>& Saved() const { return saved_; }
  int SaveCount() const { return save_count_; }

 private:
  std::vector<Course> courses_;
  std::vector<Section> sections_;
  std::vector<Student> students_;
  std::vector<Enrollment> enrollments_;
  std::vector<Enrollment> saved_;
  int save_count_ = 0;
  bool fail_load_ = false;
  bool fail_save_ = false;
};

#endif  // SRC_FAKES_FAKE_CATALOG_STORE_H_
