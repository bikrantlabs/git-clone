#pragma once

#include "git_object.h"
#include <vector>
class CommitObject : public GitObject {
private:
  CommitOrTagDict dict;

public:
  explicit CommitObject(const CommitOrTagDict &dict);

  std::string type() const override;
  std::string content() const override;
  std::string serialize() const override;
  CommitOrTagDict getDict();
  std::string get_header_value(const std::string &key);
  std::vector<std::string> get_parents();
  static CommitObject deserialize(const std::string &raw_content);
};