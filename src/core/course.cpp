// Course: one course in the catalog.

#include "core/course.h"

Course::Course() : credits_(0) {}

Course::Course(const std::string& code, const std::string& title, int credits,
               const std::vector<std::string>& prereqs)
    : code_(code), title_(title), credits_(credits), prereqs_(prereqs) {}
