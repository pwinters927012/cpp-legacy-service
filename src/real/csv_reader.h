#ifndef SRC_REAL_CSV_READER_H_
#define SRC_REAL_CSV_READER_H_

#include <fstream>
#include <string>
#include <vector>

// Reads a CSV file that has a header row. Fields are split at each comma,
// so a field can't hold a comma of its own.
//
//   CsvReader reader;
//   if (reader.Open("data/holds.csv")) {
//     std::vector<std::string> row;
//     while (reader.ReadRow(row)) {
//       std::string id = reader.Field(row, "student_id");
//     }
//   }
class CsvReader {
 public:
  // Opens the file and reads the header row. Returns false if it can't.
  bool Open(const std::string& path);

  // Reads the next row that isn't blank. Returns false at the end.
  bool ReadRow(std::vector<std::string>& row);

  // The position of a column, or -1 if the header doesn't have it.
  int Column(const std::string& name) const;

  // True if the header has every one of these columns.
  bool HasColumns(const std::vector<std::string>& names) const;

  // The value in the named column, or "" if there isn't one.
  std::string Field(const std::vector<std::string>& row,
                    const std::string& name) const;

  const std::vector<std::string>& Header() const { return header_; }

  // The line number of the row ReadRow() returned last. The header is line 1.
  int LineNumber() const { return line_number_; }

  // Splits one line at each comma. Drops a trailing '\r'.
  static std::vector<std::string> SplitLine(const std::string& line);

 private:
  std::ifstream file_;
  std::vector<std::string> header_;
  int line_number_ = 0;
};

#endif  // SRC_REAL_CSV_READER_H_
