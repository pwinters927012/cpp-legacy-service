// std::string wrappers that call the char array legacy functions.

#include "legacy_bridge/legacy_bridge.h"

void LegacyReset() { ResetTables(); }

int LegacyAddSection(const std::string& section_id,
                     const std::string& course_code, int capacity,
                     int enrolled) {
  char id[ID_LEN];
  char code[CODE_LEN];
  StrToBuf(section_id, id, ID_LEN);
  StrToBuf(course_code, code, CODE_LEN);
  return AddSection(id, code, capacity, enrolled);
}

int LegacyWaitlistAdd(const std::string& section_id,
                      const std::string& student_id) {
  char section[ID_LEN];
  char student[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  StrToBuf(student_id, student, ID_LEN);
  return WaitlistAdd(section, student);
}

int LegacyEnroll(const std::string& student_id, const std::string& section_id) {
  char student[ID_LEN];
  char section[ID_LEN];
  StrToBuf(student_id, student, ID_LEN);
  StrToBuf(section_id, section, ID_LEN);
  return processEnroll(student, section);
}

int LegacyDrop(const std::string& student_id, const std::string& section_id,
               std::string& promoted_id) {
  char student[ID_LEN];
  char section[ID_LEN];
  char promoted[ID_LEN];
  StrToBuf(student_id, student, ID_LEN);
  StrToBuf(section_id, section, ID_LEN);
  promoted[0] = '\0';
  int result = processDrop(student, section, promoted);
  promoted_id = promoted;
  return result;
}

int LegacySeatsLeft(const std::string& section_id) {
  char section[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  return SeatsLeft(section);
}

int LegacyEnrolled(const std::string& section_id) {
  char section[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  return GetEnrolled(section);
}

int LegacyWaitlistLength(const std::string& section_id) {
  char section[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  return WaitlistLength(section);
}

int LegacyWaitlistPosition(const std::string& section_id,
                           const std::string& student_id) {
  char section[ID_LEN];
  char student[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  StrToBuf(student_id, student, ID_LEN);
  return WaitlistPosition(section, student);
}

int LegacyWaitlist(const std::string& section_id,
                   std::vector<std::string>& student_ids) {
  char section[ID_LEN];
  StrToBuf(section_id, section, ID_LEN);
  student_ids.clear();
  int length = WaitlistLength(section);
  for (int i = 0; i < length; ++i) {
    char student[ID_LEN];
    if (WaitlistGet(section, i, student) == REG_OK) {
      student_ids.push_back(student);
    }
  }
  return length;
}
