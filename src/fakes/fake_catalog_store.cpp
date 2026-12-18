#include "fakes/fake_catalog_store.h"

bool FakeCatalogStore::Load(Catalog& catalog) {
  if (fail_load_) return false;
  for (const Course& course : courses_) catalog.AddCourse(course);
  for (const Section& section : sections_) catalog.AddSection(section);
  for (const Student& student : students_) catalog.AddStudent(student);
  return true;
}

bool FakeCatalogStore::LoadEnrollments(std::vector<Enrollment>& enrollments) {
  if (fail_load_) return false;
  for (const Enrollment& enrollment : enrollments_) {
    enrollments.push_back(enrollment);
  }
  return true;
}

bool FakeCatalogStore::SaveEnrollments(
    const std::vector<Enrollment>& enrollments) {
  ++save_count_;
  if (fail_save_) return false;
  saved_ = enrollments;
  return true;
}
