#ifndef SRC_FAKES_FAKE_NOTIFIER_H_
#define SRC_FAKES_FAKE_NOTIFIER_H_

#include <string>
#include <vector>

#include "interfaces/notifier.h"

// One message the fake notifier was asked to send.
struct SentMessage {
  std::string student_id;
  std::string subject;
  std::string body;
  bool delivered;
};

// A notifier for tests and scenarios. It keeps every message instead of
// sending it. You can make it fail on one send, or on every send.
class FakeNotifier : public Notifier {
 public:
  bool Send(const std::string& student_id, const std::string& subject,
            const std::string& body) override;

  // Makes the nth send fail, counting from 1. Pass 0 to turn it off.
  void SetFailOn(int nth_send) { fail_on_ = nth_send; }
  void SetFailAll(bool fail_all) { fail_all_ = fail_all; }

  // Every send attempt, in order, including the ones that failed.
  const std::vector<SentMessage>& Sent() const { return sent_; }
  int DeliveredCount() const;

 private:
  std::vector<SentMessage> sent_;
  int fail_on_ = 0;
  bool fail_all_ = false;
};

#endif  // SRC_FAKES_FAKE_NOTIFIER_H_
