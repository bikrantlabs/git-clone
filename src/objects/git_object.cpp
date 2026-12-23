#include "git_object.h"
#include "blob.h"
#include <stdexcept>

std::unique_ptr<GitObject>
GitObject::deserialize(const std::string &serialized) {
  const auto separator = serialized.find('\0');
  if (separator == std::string::npos) {
    throw std::runtime_error("Invalid Git object: missing header separator");
  }

  const auto type_end = serialized.find(' ');
  if (type_end == std::string::npos || type_end >= separator) {
    throw std::runtime_error("Invalid Git object: malformed header");
  }

  const auto object_type = serialized.substr(0, type_end);
  if (object_type == "blob") {
    return std::make_unique<Blob>(Blob::deserialize(serialized));
  }

  throw std::runtime_error("Unsupported Git object type: " + object_type);
}