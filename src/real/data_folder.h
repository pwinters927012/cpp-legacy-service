#ifndef SRC_REAL_DATA_FOLDER_H_
#define SRC_REAL_DATA_FOLDER_H_

#include <string>

// Finds the CSV files the service reads. A scenario can have its own folder
// of CSV files. A file there replaces the file with the same name in data/.
class DataFolder {
 public:
  explicit DataFolder(const std::string& data_dir,
                      const std::string& overlay_dir = "");

  // The path to read file_name from: the scenario folder's copy if it has
  // one, otherwise the copy in the data folder.
  std::string PathFor(const std::string& file_name) const;

  // True if PathFor(file_name) comes from the scenario folder.
  bool IsOverlaid(const std::string& file_name) const;

  const std::string& DataDir() const { return data_dir_; }
  const std::string& OverlayDir() const { return overlay_dir_; }

 private:
  std::string data_dir_;
  std::string overlay_dir_;
};

#endif  // SRC_REAL_DATA_FOLDER_H_
