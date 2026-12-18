#ifndef SRC_REAL_CSV_CATALOG_STORE_H_
#define SRC_REAL_CSV_CATALOG_STORE_H_

#include <string>
#include <vector>

#include "core/catalog.h"
#include "core/enrollment.h"
#include "interfaces/catalog_store.h"
#include "real/data_folder.h"

// Reads and writes the CSV files in the data folder:
//   courses.csv      code,title,credits,prereqs (prereqs split by ;)
//   sections.csv     section_id,course_code,term,type,capacity,days,time,
//                    instructor
//   students.csv     student_id,name,class_year
//   transcripts.csv  student_id,course_code,grade
//   enrollments.csv  student_id,section_id,status,timestamp
class CsvCatalogStore : public CatalogStore {
 public:
  explicit CsvCatalogStore(const DataFolder& folder);

  bool Load(Catalog& catalog) override;
  bool LoadEnrollments(std::vector<Enrollment>& enrollments) override;
  bool SaveEnrollments(const std::vector<Enrollment>& enrollments) override;

  // Where SaveEnrollments() writes. Starts as the data folder's
  // enrollments.csv. If load_saved_first is true, LoadEnrollments() reads
  // this file when it exists, and the seed enrollments.csv when it doesn't.
  void SetSavePath(const std::string& path, bool load_saved_first);
  const std::string& SavePath() const { return save_path_; }

  // The file LoadEnrollments() read last.
  const std::string& LoadedEnrollmentsPath() const { return loaded_path_; }

  // The file that failed last, or "" if nothing failed.
  const std::string& LastError() const { return last_error_; }

 private:
  bool LoadCourses(Catalog& catalog);
  bool LoadSections(Catalog& catalog);
  bool LoadStudents(Catalog& catalog);
  bool LoadTranscripts(Catalog& catalog);

  const DataFolder& folder_;
  std::string save_path_;
  bool load_saved_first_ = false;
  std::string loaded_path_;
  std::string last_error_;
};

#endif  // SRC_REAL_CSV_CATALOG_STORE_H_
