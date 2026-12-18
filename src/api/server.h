#ifndef SRC_API_SERVER_H_
#define SRC_API_SERVER_H_

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "api/api_types.h"
#include "interfaces/logger.h"

namespace httplib {
class Server;
}

// Connects HTTP requests to the route table. It gives each request an id
// (0001, 0002, ...), calls the handler, adds the X-Request-Id header, and
// turns anything unexpected into a 500 INTERNAL error.
//
// Handle() runs a request without the network. --replay and the tests use
// it. Listen() and StartInBackground() serve real HTTP on 127.0.0.1.
class Server {
 public:
  Server(RegistrationService& service, Logger& logger,
         const std::vector<Route>& routes);
  ~Server();

  Server(const Server&) = delete;
  Server& operator=(const Server&) = delete;

  // Runs one request through the route table.
  ApiResponse Handle(const std::string& method, const std::string& path,
                     const std::map<std::string, std::string>& params);

  // Runs a line like "POST /enroll?student=104233&section=30117".
  ApiResponse HandleLine(const std::string& request_line);

  // The id the last request got, like "0042".
  std::string LastRequestId() const;

  // Claims the port on 127.0.0.1. Returns false if it's in use.
  bool Bind(int port);

  // Serves HTTP on the bound port until Stop() is called.
  bool Run();

  // Bind() and then Run().
  bool Listen(int port);

  // Serves HTTP on a background thread and returns once it's ready. Pass 0
  // to pick any free port, then read it with Port(). Returns false if the
  // port can't be used.
  bool StartInBackground(int port);

  // The port the server is listening on, or 0.
  int Port() const { return port_; }

  void Stop();

  // Splits "POST /enroll?student=1&term=2027SP" into its parts. Returns
  // false if the line doesn't start with a method and a path.
  static bool ParseRequestLine(const std::string& line, std::string& method,
                               std::string& path,
                               std::map<std::string, std::string>& params);

  // True if nothing is listening on 127.0.0.1 at this port.
  static bool IsPortFree(int port);

  // Escapes text so it can go inside a JSON string.
  static std::string JsonEscape(const std::string& text);

 private:
  ApiResponse Dispatch(ApiRequest& request);
  void SetUpHttp();

  RegistrationService& service_;
  Logger& logger_;
  std::vector<Route> routes_;
  std::unique_ptr<httplib::Server> http_;
  std::thread thread_;
  std::mutex mutex_;
  int next_request_ = 1;
  std::string last_request_id_;
  int port_ = 0;
};

#endif  // SRC_API_SERVER_H_
