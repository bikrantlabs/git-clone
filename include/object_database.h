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
   * generate and Return the SHA-Hash for the object
   */
  static std::string generate_hash(GitObject &object);

  /**
   * Write the object in the repository.
   */
  static std::string write(GitObject &object, Repository &repo);

  /**
   * Build the GitObject from provided hash in the repo
   */
  static std::unique_ptr<GitObject> read(const std::string &sha,
                                         Repository &repo);

  /**
   * Git has lots of way of refering the object: full hash, short hash, tags
   * The find_object method helps to find full object by taking in different
   * type of identifier
   */
  static std::string find_object(Repository &repo, const std::string &sha,
                                 bool follow = true);
};