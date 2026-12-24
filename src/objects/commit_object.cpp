#include "commit_object.h"
#include "git_object.h"

CommitObject::CommitObject(const CommitOrTagDict &dict) : dict(dict) {}

std::string CommitObject::type() const { return "commit"; }

std::string CommitObject::content() const {
  return this->serialize_commit_or_tag(this->dict);
}

std::string CommitObject::serialize() const {
  const std::string commit_content = content();
  return "commit " + std::to_string(commit_content.size()) + '\0' +
         commit_content;
}

CommitObject CommitObject::deserialize(const std::string &raw_content) {
  return CommitObject(GitObject::parse_commit_or_tag(raw_content));
}

CommitOrTagDict CommitObject::getDict() { return this->dict; }

std::string CommitObject::get_header_value(const std::string &key) {
  for (const auto &header : this->dict.headers) {
    if (header.first == key) {
      return header.second;
    }
  }

  throw std::runtime_error("Header not found: " + key);
}

std::vector<std::string> CommitObject::get_parents() {
  std::vector<std::string> values;

  for (const auto &header : this->dict.headers) {
    if (header.first == "parent") {
      values.push_back(header.second);
    }
  }

  return values;
}