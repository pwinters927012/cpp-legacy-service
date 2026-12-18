// Catalog: stores courses, sections and students and finds them by id.

#include "core/catalog.h"

void Catalog::AddCourse(const Course& course) { courses_.push_back(course); }

void Catalog::AddSection(const Section& section) {
  sections_.push_back(section);
}

void Catalog::AddStudent(const Student& student) {
  students_.push_back(student);
}

int Catalog::FindCourse(const std::string& code) const {
  for (size_t i = 0; i < courses_.size(); ++i) {
    if (courses_.at(i).code() == code) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

int Catalog::FindSection(const std::string& id) const {
  for (size_t i = 0; i < sections_.size(); ++i) {
    if (sections_.at(i).id() == id) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

int Catalog::FindStudent(const std::string& id) const {
  for (size_t i = 0; i < students_.size(); ++i) {
    if (students_.at(i).id() == id) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

const Course& Catalog::CourseAt(int index) const { return courses_.at(index); }

const Section& Catalog::SectionAt(int index) const {
  return sections_.at(index);
}

Section& Catalog::SectionAt(int index) { return sections_.at(index); }

const Student& Catalog::StudentAt(int index) const {
  return students_.at(index);
}

Student& Catalog::StudentAt(int index) { return students_.at(index); }

int Catalog::CourseCount() const { return static_cast<int>(courses_.size()); }

int Catalog::SectionCount() const { return static_cast<int>(sections_.size()); }

int Catalog::StudentCount() const { return static_cast<int>(students_.size()); }

std::vector<int> Catalog::SectionsForTerm(const std::string& term) const {
  std::vector<int> matches;
  for (size_t i = 0; i < sections_.size(); ++i) {
    if (sections_.at(i).term() == term) {
      matches.push_back(static_cast<int>(i));
    }
  }
  return matches;
}
