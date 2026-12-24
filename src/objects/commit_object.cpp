#include "commit_object.h"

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