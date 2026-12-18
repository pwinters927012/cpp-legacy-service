#include "real/csv_catalog_store.h"

#include <fstream>
#include <sstream>

#include "real/csv_reader.h"

namespace {

int ToNumber(const std::string& text) {
  std::istringstream stream(text);
  int number = 0;
  stream >> number;
  return number;
}

std::vector<std::string> SplitPrereqs(const std::string& text) {
  std::vector<std::string> codes;
  std::istringstream stream(text);
  std::string code;
  while (std::getline(stream, code, ';')) {
    if (!code.empty()) {
      codes.push_back(code);
    }
  }
  return codes;
}

}  // namespace

CsvCatalogStore::CsvCatalogStore(const DataFolder& folder)
    : folder_(folder), save_path_(folder.DataDir() + "/enrollments.csv") {}

void CsvCatalogStore::SetSavePath(const std::string& path,
                                  bool load_saved_first) {
  save_path_ = path;
  load_saved_first_ = load_saved_first;
}

bool CsvCatalogStore::Load(Catalog& catalog) {
  last_error_ = "";
  return LoadCourses(catalog) && LoadSections(catalog) &&
         LoadStudents(catalog) && LoadTranscripts(catalog);
}

bool CsvCatalogStore::LoadCourses(Catalog& catalog) {
  CsvReader reader;
  if (!reader.Open(folder_.PathFor("courses.csv")) ||
      !reader.HasColumns({"code", "title", "credits", "prereqs"})) {
    last_error_ = "courses.csv";
    return false;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    catalog.AddCourse(Course(reader.Field(row, "code"),
                             reader.Field(row, "title"),
                             ToNumber(reader.Field(row, "credits")),
                             SplitPrereqs(reader.Field(row, "prereqs"))));
  }
  return true;
}

bool CsvCatalogStore::LoadSections(Catalog& catalog) {
  CsvReader reader;
  if (!reader.Open(folder_.PathFor("sections.csv")) ||
      !reader.HasColumns({"section_id", "course_code", "term", "type",
                          "capacity", "days", "time", "instructor"})) {
    last_error_ = "sections.csv";
    return false;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    // The service counts enrolled seats from the enrollments, so start at 0.
    catalog.AddSection(Section(
        reader.Field(row, "section_id"), reader.Field(row, "course_code"),
        reader.Field(row, "term"), reader.Field(row, "type"),
        ToNumber(reader.Field(row, "capacity")), 0, reader.Field(row, "days"),
        reader.Field(row, "time"), reader.Field(row, "instructor")));
  }
  return true;
}

bool CsvCatalogStore::LoadStudents(Catalog& catalog) {
  CsvReader reader;
  if (!reader.Open(folder_.PathFor("students.csv")) ||
      !reader.HasColumns({"student_id", "name", "class_year"})) {
    last_error_ = "students.csv";
    return false;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    catalog.AddStudent(Student(reader.Field(row, "student_id"),
                               reader.Field(row, "name"),
                               reader.Field(row, "class_year")));
  }
  return true;
}

bool CsvCatalogStore::LoadTranscripts(Catalog& catalog) {
  CsvReader reader;
  if (!reader.Open(folder_.PathFor("transcripts.csv")) ||
      !reader.HasColumns({"student_id", "course_code", "grade"})) {
    last_error_ = "transcripts.csv";
    return false;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    int index = catalog.FindStudent(reader.Field(row, "student_id"));
    if (index >= 0) {
      catalog.StudentAt(index).RecordGrade(reader.Field(row, "course_code"),
                                           reader.Field(row, "grade"));
    }
  }
  return true;
}

bool CsvCatalogStore::LoadEnrollments(std::vector<Enrollment>& enrollments) {
  loaded_path_ = folder_.PathFor("enrollments.csv");
  if (load_saved_first_) {
    std::ifstream saved(save_path_);
    if (saved.is_open()) {
      loaded_path_ = save_path_;
    }
  }
  CsvReader reader;
  if (!reader.Open(loaded_path_) ||
      !reader.HasColumns({"student_id", "section_id", "status", "timestamp"})) {
    last_error_ = "enrollments.csv";
    return false;
  }
  std::vector<std::string> row;
  while (reader.ReadRow(row)) {
    enrollments.push_back(Enrollment(
        reader.Field(row, "student_id"), reader.Field(row, "section_id"),
        reader.Field(row, "status"), reader.Field(row, "timestamp"), ""));
  }
  return true;
}

bool CsvCatalogStore::SaveEnrollments(
    const std::vector<Enrollment>& enrollments) {
  std::ofstream file(save_path_);
  if (!file.is_open()) {
    last_error_ = "enrollments.csv";
    return false;
  }
  file << "student_id,section_id,status,timestamp\n";
  for (const Enrollment& enrollment : enrollments) {
    file << enrollment.student_id() << "," << enrollment.section_id() << ","
         << enrollment.status() << "," << enrollment.timestamp() << "\n";
  }
  return file.good();
}
