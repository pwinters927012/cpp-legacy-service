#include "fakes/fake_clock.h"

#include <cstdlib>
#include <iomanip>
#include <sstream>

namespace {

// Days from 1970-01-01 to the given date (proleptic Gregorian calendar).
long long DaysFromCivil(long long year, int month, int day) {
  year -= month <= 2 ? 1 : 0;
  const long long era = (year >= 0 ? year : year - 399) / 400;
  const long long year_of_era = year - era * 400;
  const long long day_of_year =
      (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
  const long long day_of_era =
      year_of_era * 365 + year_of_era / 4 - year_of_era / 100 + day_of_year;
  return era * 146097 + day_of_era - 719468;
}

void CivilFromDays(long long days, long long& year, int& month, int& day) {
  days += 719468;
  const long long era = (days >= 0 ? days : days - 146096) / 146097;
  const long long day_of_era = days - era * 146097;
  const long long year_of_era = (day_of_era - day_of_era / 1460 +
                                 day_of_era / 36524 - day_of_era / 146096) /
                                365;
  const long long day_of_year =
      day_of_era - (365 * year_of_era + year_of_era / 4 - year_of_era / 100);
  const long long mp = (5 * day_of_year + 2) / 153;
  day = static_cast<int>(day_of_year - (153 * mp + 2) / 5 + 1);
  month = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
  year = year_of_era + era * 400 + (month <= 2 ? 1 : 0);
}

bool AllDigits(const std::string& text, size_t start, size_t count) {
  for (size_t i = start; i < start + count; ++i) {
    if (text[i] < '0' || text[i] > '9') return false;
  }
  return true;
}

bool ParseTime(const std::string& time, long long& seconds) {
  // 0123456789012345678
  // 2027-01-11T06:59:50
  if (time.size() != 19 || time[4] != '-' || time[7] != '-' ||
      time[10] != 'T' || time[13] != ':' || time[16] != ':') {
    return false;
  }
  if (!AllDigits(time, 0, 4) || !AllDigits(time, 5, 2) ||
      !AllDigits(time, 8, 2) || !AllDigits(time, 11, 2) ||
      !AllDigits(time, 14, 2) || !AllDigits(time, 17, 2)) {
    return false;
  }
  const long long year = std::atoll(time.substr(0, 4).c_str());
  const int month = std::atoi(time.substr(5, 2).c_str());
  const int day = std::atoi(time.substr(8, 2).c_str());
  const int hour = std::atoi(time.substr(11, 2).c_str());
  const int minute = std::atoi(time.substr(14, 2).c_str());
  const int second = std::atoi(time.substr(17, 2).c_str());
  if (month < 1 || month > 12 || day < 1 || hour > 23 || minute > 59 ||
      second > 59) {
    return false;
  }
  // Reject dates like Feb 30 by converting there and back.
  long long check_year = 0;
  int check_month = 0;
  int check_day = 0;
  const long long days = DaysFromCivil(year, month, day);
  CivilFromDays(days, check_year, check_month, check_day);
  if (check_year != year || check_month != month || check_day != day) {
    return false;
  }
  seconds = days * 86400 + hour * 3600 + minute * 60 + second;
  return true;
}

std::string FormatTime(long long seconds) {
  long long days = seconds / 86400;
  long long rest = seconds % 86400;
  if (rest < 0) {
    rest += 86400;
    days -= 1;
  }
  long long year = 0;
  int month = 0;
  int day = 0;
  CivilFromDays(days, year, month, day);
  std::ostringstream text;
  text << std::setfill('0') << std::setw(4) << year << '-' << std::setw(2)
       << month << '-' << std::setw(2) << day << 'T' << std::setw(2)
       << rest / 3600 << ':' << std::setw(2) << (rest % 3600) / 60 << ':'
       << std::setw(2) << rest % 60;
  return text.str();
}

}  // namespace

FakeClock::FakeClock(const std::string& start, int step_seconds)
    : seconds_(0), step_seconds_(step_seconds) {
  SetTime(start);
}

std::string FakeClock::Now() const {
  const std::string time = FormatTime(seconds_);
  seconds_ += step_seconds_;
  ++call_count_;
  return time;
}

void FakeClock::SetTime(const std::string& time) {
  long long seconds = 0;
  if (ParseTime(time, seconds)) seconds_ = seconds;
}

void FakeClock::SetStepSeconds(int step_seconds) {
  step_seconds_ = step_seconds;
}

void FakeClock::AdvanceSeconds(long long seconds) { seconds_ += seconds; }

std::string FakeClock::Peek() const { return FormatTime(seconds_); }

bool FakeClock::IsValidTime(const std::string& time) {
  long long seconds = 0;
  return ParseTime(time, seconds);
}
