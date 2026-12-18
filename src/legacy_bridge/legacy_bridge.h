// legacy_bridge.h
// Newer glue between the std::string code and the 2005 legacy module.
// The legacy functions take char arrays. These take and return
// std::string, so core/ and api/ never handle char arrays themselves.
// Return codes are the legacy ones from reg_legacy.h.
#ifndef SRC_LEGACY_BRIDGE_LEGACY_BRIDGE_H_
#define SRC_LEGACY_BRIDGE_LEGACY_BRIDGE_H_

#include <string>
#include <vector>

#include "legacy/reg_legacy.h"

// Clears the legacy tables.
void LegacyReset();

int LegacyAddSection(const std::string& section_id,
                     const std::string& course_code, int capacity,
                     int enrolled);
int LegacyWaitlistAdd(const std::string& section_id,
                      const std::string& student_id);

// REG_ENROLLED, REG_WAITLISTED or an ERR_ code.
int LegacyEnroll(const std::string& student_id, const std::string& section_id);

// REG_ENROLLED, REG_WAITLISTED, REG_PROMOTED or an ERR_ code. When a
// waitlisted student moves into the open seat, promoted_id holds their id.
// Otherwise it's "".
int LegacyDrop(const std::string& student_id, const std::string& section_id,
               std::string& promoted_id);

// These return ERR_NOT_FOUND when the section isn't in the table.
int LegacySeatsLeft(const std::string& section_id);
int LegacyEnrolled(const std::string& section_id);
int LegacyWaitlistLength(const std::string& section_id);

// 1 is first in line. 0 means not on the list.
int LegacyWaitlistPosition(const std::string& section_id,
                           const std::string& student_id);

// Fills student_ids with the waitlist, first in line first.
int LegacyWaitlist(const std::string& section_id,
                   std::vector<std::string>& student_ids);

#endif  // SRC_LEGACY_BRIDGE_LEGACY_BRIDGE_H_
