#include "real/csv_reader.h"

#include <sstream>

bool CsvReader::Open(const std::string& path) {
  file_.open(path);
  if (!file_.is_open()) {
    return false;
  }
  std::string line;
  if (!std::getline(file_, line)) {
    return false;
  }
  line_number_ = 1;
  header_ = SplitLine(line);
  return true;
}

bool CsvReader::ReadRow(std::vector<std::string>& row) {
  std::string line;
  while (std::getline(file_, line)) {
    ++line_number_;
    if (!line.empty() && line[line.size() - 1] == '\r') {
      line.erase(line.size() - 1);
    }
    if (!line.empty()) {
      row = SplitLine(line);
      return true;
    }
  }
  return false;
}

int CsvReader::Column(const std::string& name) const {
  for (size_t i = 0; i < header_.size(); ++i) {
    if (header_[i] == name) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

bool CsvReader::HasColumns(const std::vector<std::string>& names) const {
  for (size_t i = 0; i < names.size(); ++i) {
    if (Column(names[i]) < 0) {
      return false;
    }
  }
  return true;
}

std::string CsvReader::Field(const std::vector<std::string>& row,
                             const std::string& name) const {
  int index = Column(name);
  if (index < 0 || index >= static_cast<int>(row.size())) {
    return "";
  }
  return row[index];
}

std::vector<std::string> CsvReader::SplitLine(const std::string& line) {
  std::string text = line;
  if (!text.empty() && text[text.size() - 1] == '\r') {
    text.erase(text.size() - 1);
  }
  std::vector<std::string> fields;
  std::istringstream stream(text);
  std::string field;
  while (std::getline(stream, field, ',')) {
    fields.push_back(field);
  }
  if (!text.empty() && text[text.size() - 1] == ',') {
    fields.push_back("");
  }
  return fields;
}
