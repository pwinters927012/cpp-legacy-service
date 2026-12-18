#include "real/outbox_notifier.h"

#include <fstream>

namespace {

// Wraps a field in quotes so commas in it stay in one field.
std::string QuoteField(const std::string& text) {
  std::string quoted = "\"";
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '"') {
      quoted += "\"\"";
    } else if (text[i] == '\n' || text[i] == '\r') {
      quoted += ' ';
    } else {
      quoted += text[i];
    }
  }
  quoted += "\"";
  return quoted;
}

}  // namespace

OutboxNotifier::OutboxNotifier(const Clock& clock, const std::string& path)
    : clock_(clock), path_(path) {}

bool OutboxNotifier::Send(const std::string& student_id,
                          const std::string& subject, const std::string& body) {
  bool is_new = true;
  std::ifstream existing(path_);
  if (existing.is_open() &&
      existing.peek() != std::ifstream::traits_type::eof()) {
    is_new = false;
  }
  existing.close();

  std::ofstream outbox(path_, std::ios::app);
  if (!outbox.is_open()) {
    return false;
  }
  if (is_new) {
    outbox << "sent_at,student_id,subject,body\n";
  }
  outbox << clock_.Now() << "," << student_id << "," << QuoteField(subject)
         << "," << QuoteField(body) << "\n";
  return outbox.good();
}
