#ifndef SRC_INTERFACES_CATALOG_STORE_H_
#define SRC_INTERFACES_CATALOG_STORE_H_

#include <vector>

class Catalog;
class Enrollment;

// Loads and saves registration data.
class CatalogStore {
 public:
  virtual ~CatalogStore() = default;

  // Adds courses, sections and students to the catalog. Each student gets
  // their completed courses from their transcript. Returns false if
  // something couldn't be read.
  virtual bool Load(Catalog& catalog) = 0;

  // Adds every saved enrollment to the list.
  virtual bool LoadEnrollments(std::vector<Enrollment>& enrollments) = 0;

  // Replaces the saved enrollments with this list.
  virtual bool SaveEnrollments(const std::vector<Enrollment>& enrollments) = 0;
};

#endif  // SRC_INTERFACES_CATALOG_STORE_H_
