#include "api/server.h"

#include <httplib.h>

#include <cctype>
#include <cstdio>
#include <exception>
#include <sstream>

namespace {

const char kHost[] = "127.0.0.1";

std::string FormatRequestId(int number) {
  char buffer[16];
  std::snprintf(buffer, sizeof(buffer), "%04d", number);
  return buffer;
}

std::string ErrorBody(const std::string& error, const std::string& message,
                      const std::string& request_id) {
  std::ostringstream body;
  body << "{\"error\":\"" << Server::JsonEscape(error) << "\",\"message\":\""
       << Server::JsonEscape(message) << "\",\"request_id\":\""
       << Server::JsonEscape(request_id) << "\"}";
  return body.str();
}

// Turns "%20" and "+" back into spaces, and so on.
std::string UrlDecode(const std::string& text) {
  std::string decoded;
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '+') {
      decoded += ' ';
    } else if (text[i] == '%' && i + 2 < text.size() &&
               std::isxdigit(static_cast<unsigned char>(text[i + 1])) &&
               std::isxdigit(static_cast<unsigned char>(text[i + 2]))) {
      decoded +=
          static_cast<char>(std::stoi(text.substr(i + 1, 2), nullptr, 16));
      i += 2;
    } else {
      decoded += text[i];
    }
  }
  return decoded;
}

// Adds "a=1&b=2" to params. A name that's already there keeps its first value.
void AddQueryParams(const std::string& query,
                    std::map<std::string, std::string>& params) {
  std::istringstream pairs(query);
  std::string pair;
  while (std::getline(pairs, pair, '&')) {
    if (pair.empty()) continue;
    size_t equals = pair.find('=');
    std::string key = UrlDecode(pair.substr(0, equals));
    std::string value =
        equals == std::string::npos ? "" : UrlDecode(pair.substr(equals + 1));
    if (params.find(key) == params.end()) {
      params[key] = value;
    }
  }
}

// "student=104233 section=30117" for the log.
std::string DescribeParams(const std::map<std::string, std::string>& params) {
  std::string text;
  for (const auto& entry : params) {
    if (!text.empty()) text += " ";
    text += entry.first + "=" + entry.second;
  }
  return text;
}

// httplib's default lets a second server share the port. We want a clear
// "port in use" error instead, so only allow a quick restart.
void SocketOptions(socket_t sock) {
#ifdef _WIN32
  httplib::set_socket_opt(sock, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, 1);
#else
  httplib::set_socket_opt(sock, SOL_SOCKET, SO_REUSEADDR, 1);
#endif
}

std::unique_ptr<httplib::Server> MakeHttpServer() {
  std::unique_ptr<httplib::Server> http(new httplib::Server());
  http->set_socket_options(&SocketOptions);
  return http;
}

}  // namespace

Server::Server(RegistrationService& service, Logger& logger,
               const std::vector<Route>& routes)
    : service_(service), logger_(logger), routes_(routes) {}

Server::~Server() { Stop(); }

ApiResponse Server::Handle(const std::string& method, const std::string& path,
                           const std::map<std::string, std::string>& params) {
  std::lock_guard<std::mutex> lock(mutex_);
  ApiRequest request;
  request.method = method;
  request.path = path;
  request.params = params;
  request.request_id = FormatRequestId(next_request_++);
  last_request_id_ = request.request_id;
  return Dispatch(request);
}

ApiResponse Server::HandleLine(const std::string& request_line) {
  std::string method;
  std::string path;
  std::map<std::string, std::string> params;
  if (!ParseRequestLine(request_line, method, path, params)) {
    ApiResponse response;
    response.status = 400;
    response.body =
        ErrorBody("BAD_REQUEST",
                  "Can't read the request line '" + request_line + "'.", "");
    return response;
  }
  return Handle(method, path, params);
}

std::string Server::LastRequestId() const { return last_request_id_; }

ApiResponse Server::Dispatch(ApiRequest& request) {
  const std::string& id = request.request_id;
  std::string described = DescribeParams(request.params);
  logger_.Log(LogLevel::kInfo, "Server", id,
              "request " + request.method + " " + request.path +
                  (described.empty() ? "" : " " + described));

  ApiResponse response;
  bool path_found = false;
  const Route* match = nullptr;
  for (const Route& route : routes_) {
    if (request.path == route.path) {
      path_found = true;
      if (request.method == route.method) {
        match = &route;
        break;
      }
    }
  }

  if (match == nullptr && !path_found) {
    response.status = 404;
    response.body = ErrorBody("NOT_FOUND",
                              "There's no route for " + request.path + ".", id);
  } else if (match == nullptr) {
    response.status = 405;
    response.body =
        ErrorBody("METHOD_NOT_ALLOWED",
                  request.path + " doesn't take " + request.method + ".", id);
  } else {
    try {
      match->handler(service_, request, response);
    } catch (const std::exception& error) {
      logger_.Log(LogLevel::kError, "Server", id,
                  std::string("unexpected error: ") + error.what());
      response = ApiResponse();
      response.status = 500;
      response.body = ErrorBody(
          "INTERNAL", "Something went wrong. The log has the details.", id);
    } catch (...) {
      logger_.Log(LogLevel::kError, "Server", id,
                  "unexpected error of unknown type");
      response = ApiResponse();
      response.status = 500;
      response.body = ErrorBody(
          "INTERNAL", "Something went wrong. The log has the details.", id);
    }
  }

  std::ostringstream status;
  status << "response status=" << response.status;
  logger_.Log(LogLevel::kInfo, "Server", id, status.str());
  return response;
}

void Server::SetUpHttp() {
  http_ = MakeHttpServer();
  // One worker thread, so requests run one at a time, in order.
  http_->new_task_queue = [] { return new httplib::ThreadPool(1); };
  // Every request, whatever its path, goes through Handle().
  // Every request, whatever its path, goes through Handle(). These run after
  // httplib has read the request body, so POST form fields are there.
  httplib::Server::Handler adapter = [this](
                                         const httplib::Request& http_request,
                                         httplib::Response& http_response) {
    std::map<std::string, std::string> params;
    for (const auto& entry : http_request.params) {
      if (params.find(entry.first) == params.end()) {
        params[entry.first] = entry.second;
      }
    }
    // Form fields in a POST body count as parameters too.
    const std::string type = http_request.get_header_value("Content-Type");
    if (type.find("application/x-www-form-urlencoded") != std::string::npos) {
      AddQueryParams(http_request.body, params);
    }
    ApiResponse response =
        Handle(http_request.method, http_request.path, params);
    http_response.status = response.status;
    http_response.set_header("X-Request-Id", LastRequestId());
    // End every body with a newline so curl output ends on its own line.
    http_response.set_content(response.body + "\n", "application/json");
  };
  const char kAnyPath[] = ".*";
  http_->Get(kAnyPath, adapter);
  http_->Post(kAnyPath, adapter);
  http_->Put(kAnyPath, adapter);
  http_->Patch(kAnyPath, adapter);
  http_->Delete(kAnyPath, adapter);
}

bool Server::Bind(int port) {
  SetUpHttp();
  if (!http_->bind_to_port(kHost, port)) {
    return false;
  }
  port_ = port;
  return true;
}

bool Server::Run() { return http_ && http_->listen_after_bind(); }

bool Server::Listen(int port) { return Bind(port) && Run(); }

bool Server::StartInBackground(int port) {
  SetUpHttp();
  if (port == 0) {
    port = http_->bind_to_any_port(kHost);
    if (port <= 0) return false;
  } else if (!http_->bind_to_port(kHost, port)) {
    return false;
  }
  port_ = port;
  thread_ = std::thread([this] { http_->listen_after_bind(); });
  http_->wait_until_ready();
  return true;
}

void Server::Stop() {
  if (http_) {
    http_->stop();
  }
  if (thread_.joinable()) {
    thread_.join();
  }
  port_ = 0;
}

bool Server::ParseRequestLine(const std::string& line, std::string& method,
                              std::string& path,
                              std::map<std::string, std::string>& params) {
  std::istringstream words(line);
  std::string target;
  if (!(words >> method >> target) || target.empty() || target[0] != '/') {
    return false;
  }
  size_t question = target.find('?');
  path = target.substr(0, question);
  if (question == std::string::npos) {
    return true;
  }
  AddQueryParams(target.substr(question + 1), params);
  return true;
}

bool Server::IsPortFree(int port) {
  std::unique_ptr<httplib::Server> probe = MakeHttpServer();
  bool free = probe->bind_to_port(kHost, port);
  probe->stop();
  return free;
}

std::string Server::JsonEscape(const std::string& text) {
  std::string escaped;
  for (char c : text) {
    switch (c) {
      case '"':
        escaped += "\\\"";
        break;
      case '\\':
        escaped += "\\\\";
        break;
      case '\n':
        escaped += "\\n";
        break;
      case '\r':
        escaped += "\\r";
        break;
      case '\t':
        escaped += "\\t";
        break;
      default:
        if (static_cast<unsigned char>(c) < 0x20) {
          char buffer[8];
          std::snprintf(buffer, sizeof(buffer), "\\u%04x",
                        static_cast<unsigned char>(c));
          escaped += buffer;
        } else {
          escaped += c;
        }
    }
  }
  return escaped;
}
