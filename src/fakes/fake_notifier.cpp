#include "fakes/fake_notifier.h"

bool FakeNotifier::Send(const std::string& student_id,
                        const std::string& subject, const std::string& body) {
  const int attempt = static_cast<int>(sent_.size()) + 1;
  const bool delivered = !fail_all_ && attempt != fail_on_;
  sent_.push_back(SentMessage{student_id, subject, body, delivered});
  return delivered;
}

int FakeNotifier::DeliveredCount() const {
  int count = 0;
  for (const SentMessage& message : sent_) {
    if (message.delivered) ++count;
  }
  return count;
}
