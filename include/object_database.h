#pragma once
#include "git_object.h"
#include "repository.h"
#include <string>

struct ObjectPath {
  std::filesystem::path dirpath; // Get absolute path to the parent directory of
                                 // passed hashed object
  std::filesystem::path filepath; // Get absolute path to object file
};
class ObjectDatabase {
private:
  static ObjectPath get_object_path(const std::string &hash, Repository &repo);

public:
  /**
   * Write the object's content and return the SHA-Hash
   */
  static std::string generate_hash(GitObject &object);
  static std::string write(GitObject &object, Repository &repo);
  static std::unique_ptr<GitObject> read(const std::string &sha,
                                         Repository &repo);
};