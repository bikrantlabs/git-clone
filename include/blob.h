#pragma once

#include "git_object.h"
class Blob : public GitObject {
private:
  std::string fileContent;

public:
  explicit Blob(const std::string &content);

  std::string type() const override;
  std::string content() const override;
  std::string serialize() const override;
  static Blob deserialize(const std::string &raw_content);
};