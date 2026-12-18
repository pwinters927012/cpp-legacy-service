#ifndef SRC_REAL_OUTBOX_NOTIFIER_H_
#define SRC_REAL_OUTBOX_NOTIFIER_H_

#include <string>

#include "interfaces/clock.h"
#include "interfaces/notifier.h"

// "Sends" a message by adding a row to an outbox file.
// Columns: sent_at,student_id,subject,body
class OutboxNotifier : public Notifier {
 public:
  OutboxNotifier(const Clock& clock, const std::string& path);

  bool Send(const std::string& student_id, const std::string& subject,
            const std::string& body) override;

 private:
  const Clock& clock_;
  std::string path_;
};

#endif  // SRC_REAL_OUTBOX_NOTIFIER_H_
