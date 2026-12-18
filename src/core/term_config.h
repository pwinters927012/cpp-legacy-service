// Settings for the term that's open for registration. main.cpp fills
// this in from data/config.csv.
#ifndef SRC_CORE_TERM_CONFIG_H_
#define SRC_CORE_TERM_CONFIG_H_

#include <string>

struct TermConfig {
  std::string term;                 // like "2027SP"
  std::string registration_opens;   // like "2026-11-02T07:00:00"
  std::string registration_closes;  // like "2027-05-14T17:00:00"
  int max_credits;
};

#endif  // SRC_CORE_TERM_CONFIG_H_
