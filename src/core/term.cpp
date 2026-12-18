// Term code checks, like "2027SP".

#include "core/term.h"

bool IsValidTerm(const std::string& term) {
  if (term.size() != 6) {
    return false;
  }
  for (int i = 0; i < 4; ++i) {
    if (term.at(i) < '0' || term.at(i) > '9') {
      return false;
    }
  }
  std::string season = term.substr(4, 2);
  return season == "SP" || season == "SU" || season == "FA";
}
