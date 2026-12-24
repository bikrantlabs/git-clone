#pragma once

#include "git_object.h"
class CommitObject : public GitObject {
private:
  CommitOrTagDict dict;

public:
  explicit CommitObject(const CommitOrTagDict &dict);

  std::string type() const override;
  std::string content() const override;
  std::string serialize() const override;
  static CommitObject deserialize(const std::string &raw_content);
};