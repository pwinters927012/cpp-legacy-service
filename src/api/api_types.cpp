#include "api/api_types.h"

std::string ApiRequest::Param(const std::string& name) const {
  std::map<std::string, std::string>::const_iterator found = params.find(name);
  if (found == params.end()) {
    return "";
  }
  return found->second;
}

bool ApiRequest::HasParam(const std::string& name) const {
  return params.find(name) != params.end();
}
