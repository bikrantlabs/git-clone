#pragma once
#include <memory>
#include <string>
using namespace std;

/**
 * GitObject interface that can be implemented by Tree, Blob, Commit, Tag.
 */
class GitObject {
public:
  virtual string type() const = 0;
  virtual string content() const = 0;
  virtual string serialize() const = 0;

  static unique_ptr<GitObject> deserialize(const string &serialized);

  virtual ~GitObject() = default;
};