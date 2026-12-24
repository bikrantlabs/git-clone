#include "blob.h"

Blob::Blob(const std::string &content) : fileContent(content) {}

std::string Blob::type() const { return "blob"; }

std::string Blob::content() const { return fileContent; }

std::string Blob::serialize() const {
  return "blob " + std::to_string(fileContent.size()) + '\0' + fileContent;
}

Blob Blob::deserialize(const std::string &raw_content) {
  return Blob(raw_content);
}