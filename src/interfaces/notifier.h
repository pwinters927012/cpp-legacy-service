#ifndef SRC_INTERFACES_NOTIFIER_H_
#define SRC_INTERFACES_NOTIFIER_H_

#include <string>

// Sends a message to a student.
class Notifier {
 public:
  virtual ~Notifier() = default;

  // Returns true if the message went out.
  virtual bool Send(const std::string& student_id, const std::string& subject,
                    const std::string& body) = 0;
};

#endif  // SRC_INTERFACES_NOTIFIER_H_
