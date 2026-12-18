// Helpers for term codes. A term code is a four digit year followed by
// SP, SU or FA, like "2027SP".
#ifndef SRC_CORE_TERM_H_
#define SRC_CORE_TERM_H_

#include <string>

// True when the term code has the right format.
bool IsValidTerm(const std::string& term);

#endif  // SRC_CORE_TERM_H_
