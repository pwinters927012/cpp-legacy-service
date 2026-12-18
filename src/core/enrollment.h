// One student's spot in one section. The status is "ENROLLED",
// "WAITLISTED" or "DROPPED". The request id ties the enrollment back to
// the log line for the request that made it.
#ifndef SRC_CORE_ENROLLMENT_H_
#define SRC_CORE_ENROLLMENT_H_

#include <string>

const char kStatusEnrolled[] = "ENROLLED";
const char kStatusWaitlisted[] = "WAITLISTED";
const char kStatusDropped[] = "DROPPED";

class Enrollment {
 public:
  Enrollment();
  Enrollment(const std::string& student_id, const std::string& section_id,
             const std::string& status, const std::string& timestamp,
             const std::string& request_id);

  const std::string& student_id() const { return student_id_; }
  const std::string& section_id() const { return section_id_; }
  const std::string& status() const { return status_; }
  const std::string& timestamp() const { return timestamp_; }
  const std::string& request_id() const { return request_id_; }

  // True when the student holds a seat or a waitlist spot.
  bool IsActive() const;

  void set_status(const std::string& status) { status_ = status; }
  void set_timestamp(const std::string& timestamp) { timestamp_ = timestamp; }
  void set_request_id(const std::string& request_id) {
    request_id_ = request_id;
  }

 private:
  std::string student_id_;
  std::string section_id_;
  std::string status_;
  std::string timestamp_;
  std::string request_id_;
};

#endif  // SRC_CORE_ENROLLMENT_H_
