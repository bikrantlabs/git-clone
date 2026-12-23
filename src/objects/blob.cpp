#include "blob.h"
#include <charconv>
#include <stdexcept>
#include <string>

Blob::Blob(const std::string &content) : fileContent(content) {
  // Or, this->fileContent = content;
}

std::string Blob::type() const { return "blob"; }

std::string Blob::content() const { return fileContent; }

std::string Blob::serialize() const {
  return "blob " + std::to_string(fileContent.size()) + '\0' + fileContent;
}

Blob Blob::deserialize(const std::string &serialized) {
  const auto separator = serialized.find('\0');
  if (separator == std::string::npos) {
    throw std::invalid_argument("Serialized blob is missing its header separator");
  }

  const std::string header = serialized.substr(0, separator);
  constexpr char prefix[] = "blob ";
  if (header.compare(0, sizeof(prefix) - 1, prefix) != 0) {
    throw std::invalid_argument("Serialized object is not a blob");
  }

  std::size_t declared_size = 0;
  const char *size_begin = header.data() + sizeof(prefix) - 1;
  const char *size_end = header.data() + header.size();
  const auto [parsed_end, error] =
      std::from_chars(size_begin, size_end, declared_size);
  if (error != std::errc{} || parsed_end != size_end) {
    throw std::invalid_argument("Serialized blob has an invalid size");
  }

  const std::string content = serialized.substr(separator + 1);
  if (content.size() != declared_size) {
    throw std::invalid_argument("Serialized blob size does not match its content");
  }

  return Blob(content);
}