#include "real/data_folder.h"

#include <fstream>

DataFolder::DataFolder(const std::string& data_dir,
                       const std::string& overlay_dir)
    : data_dir_(data_dir), overlay_dir_(overlay_dir) {}

std::string DataFolder::PathFor(const std::string& file_name) const {
  if (IsOverlaid(file_name)) {
    return overlay_dir_ + "/" + file_name;
  }
  return data_dir_ + "/" + file_name;
}

bool DataFolder::IsOverlaid(const std::string& file_name) const {
  if (overlay_dir_.empty()) {
    return false;
  }
  std::ifstream file(overlay_dir_ + "/" + file_name);
  return file.is_open();
}
