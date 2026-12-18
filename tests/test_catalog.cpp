// Tests for Catalog, Course, Section, Student and the term and grade
// helpers.

#include <string>
#include <vector>

#include "core/catalog.h"
#include "core/course.h"
#include "core/section.h"
#include "core/student.h"
#include "core/term.h"
#include "test_runner.h"

Catalog SmallCatalog() {
  Catalog catalog;
  std::vector<std::string> none;
  std::vector<std::string> needs_151;
  needs_151.push_back("COMP 151");
  catalog.AddCourse(Course("COMP 151", "Programming I", 3, none));
  catalog.AddCourse(Course("COMP 152", "Programming II", 4, needs_151));
  catalog.AddSection(Section("20001", "COMP 151", "2027SP", "LEC", 30, 0, "MWF",
                             "09:00", "Staff"));
  catalog.AddSection(Section("20002", "COMP 152", "2027SP", "LAB", 20, 5, "TR",
                             "13:00", "Staff"));
  catalog.AddSection(Section("20007", "COMP 151", "2026FA", "LEC", 30, 0, "MWF",
                             "09:00", "Staff"));
  catalog.AddStudent(Student("300001", "Avery Quill", "2029"));
  return catalog;
}

TEST(FindCourseByCode) {
  Catalog catalog = SmallCatalog();
  int index = catalog.FindCourse("COMP 152");
  CHECK_EQ(index, 1);
  CHECK_EQ(catalog.CourseAt(index).title(), "Programming II");
  CHECK_EQ(catalog.CourseAt(index).credits(), 4);
  CHECK_EQ(catalog.CourseAt(index).prereqs().size(), 1);
  CHECK_EQ(catalog.CourseAt(index).prereqs().at(0), "COMP 151");
}

TEST(FindCourseMissingReturnsMinusOne) {
  Catalog catalog = SmallCatalog();
  CHECK_EQ(catalog.FindCourse("COMP 999"), -1);
  CHECK_EQ(catalog.FindCourse(""), -1);
}

TEST(FindSectionById) {
  Catalog catalog = SmallCatalog();
  int index = catalog.FindSection("20002");
  CHECK_EQ(index, 1);
  const Section& section = catalog.SectionAt(index);
  CHECK_EQ(section.course_code(), "COMP 152");
  CHECK_EQ(section.term(), "2027SP");
  CHECK_EQ(section.type(), "LAB");
  CHECK_EQ(section.capacity(), 20);
  CHECK_EQ(section.enrolled(), 5);
  CHECK_EQ(section.days(), "TR");
  CHECK_EQ(section.time(), "13:00");
}

TEST(FindSectionMissingReturnsMinusOne) {
  Catalog catalog = SmallCatalog();
  CHECK_EQ(catalog.FindSection("99999"), -1);
}

TEST(FindStudentById) {
  Catalog catalog = SmallCatalog();
  int index = catalog.FindStudent("300001");
  CHECK_EQ(index, 0);
  CHECK_EQ(catalog.StudentAt(index).name(), "Avery Quill");
  CHECK_EQ(catalog.FindStudent("300099"), -1);
}

TEST(CountsMatchWhatWasAdded) {
  Catalog catalog = SmallCatalog();
  CHECK_EQ(catalog.CourseCount(), 2);
  CHECK_EQ(catalog.SectionCount(), 3);
  CHECK_EQ(catalog.StudentCount(), 1);
}

TEST(EmptyCatalogFindsNothing) {
  Catalog catalog;
  CHECK_EQ(catalog.CourseCount(), 0);
  CHECK_EQ(catalog.FindSection("20001"), -1);
  CHECK(catalog.SectionsForTerm("2027SP").empty());
}

TEST(SectionsForTermKeepsFileOrderAndSkipsOtherTerms) {
  Catalog catalog = SmallCatalog();
  std::vector<int> spring = catalog.SectionsForTerm("2027SP");
  CHECK_EQ(spring.size(), 2);
  CHECK_EQ(spring.at(0), 0);
  CHECK_EQ(spring.at(1), 1);
  std::vector<int> fall = catalog.SectionsForTerm("2026FA");
  CHECK_EQ(fall.size(), 1);
  CHECK_EQ(catalog.SectionAt(fall.at(0)).id(), "20007");
  CHECK(catalog.SectionsForTerm("2027SU").empty());
}

TEST(SectionSeatCountCanChange) {
  Catalog catalog = SmallCatalog();
  catalog.SectionAt(0).set_enrolled(12);
  CHECK_EQ(catalog.SectionAt(0).enrolled(), 12);
}

TEST(StudentTracksCompletedCourses) {
  Student student("300001", "Avery Quill", "2029");
  CHECK(!student.HasCompleted("COMP 151"));
  student.AddCompleted("COMP 151");
  CHECK(student.HasCompleted("COMP 151"));
  student.AddCompleted("COMP 151");
  CHECK_EQ(student.completed().size(), 1);
}

TEST(RecordGradeCountsOnlyPassingGrades) {
  Student student("300001", "Avery Quill", "2029");
  student.RecordGrade("COMP 151", "B+");
  student.RecordGrade("MATH 120", "F");
  student.RecordGrade("WRIT 100", "W");
  student.RecordGrade("HIST 101", "P");
  CHECK(student.HasCompleted("COMP 151"));
  CHECK(!student.HasCompleted("MATH 120"));
  CHECK(!student.HasCompleted("WRIT 100"));
  CHECK(student.HasCompleted("HIST 101"));
}

TEST(PassingGrades) {
  CHECK(IsPassingGrade("A"));
  CHECK(IsPassingGrade("A-"));
  CHECK(IsPassingGrade("C+"));
  CHECK(IsPassingGrade("D"));
  CHECK(IsPassingGrade("D-"));
  CHECK(IsPassingGrade("P"));
}

TEST(FailingAndOtherGrades) {
  CHECK(!IsPassingGrade("F"));
  CHECK(!IsPassingGrade("W"));
  CHECK(!IsPassingGrade("I"));
  CHECK(!IsPassingGrade(""));
  CHECK(!IsPassingGrade("A++"));
  CHECK(!IsPassingGrade("B*"));
}

TEST(ValidTerms) {
  CHECK(IsValidTerm("2027SP"));
  CHECK(IsValidTerm("2027SU"));
  CHECK(IsValidTerm("2026FA"));
}

TEST(InvalidTerms) {
  CHECK(!IsValidTerm(""));
  CHECK(!IsValidTerm("2027"));
  CHECK(!IsValidTerm("2027WI"));
  CHECK(!IsValidTerm("27SP"));
  CHECK(!IsValidTerm("2027sp"));
  CHECK(!IsValidTerm("SP2027"));
  CHECK(!IsValidTerm("2027SPR"));
  CHECK(!IsValidTerm("20X7SP"));
}

TEST_MAIN()
