#include "object_database.h"
#include "filesystem.h"
#include "git_object.h"
#include "repository.h"
#include "sha1.h"
#include "zlib_utils.h"
std::string ObjectDatabase::write(GitObject &object, Repository &repo) {
  // get the content from object
  auto content = object.serialize();

  // hash the content
  auto hash = generate_hash(object);

  // Compress the content
  auto compressed = zlib_utils::compress(content);
  auto object_path = get_object_path(hash, repo);

  FileSystem::create_file(object_path.filepath);
  FileSystem::write(object_path.filepath, compressed);

  return hash;
}
ObjectPath ObjectDatabase::get_object_path(const std::string &hash,
                                           Repository &repo) {
  if (hash.length() != 40) {
    throw runtime_error("Invalid hash length. Should be 40! Received: " +
                        std::to_string(hash.length()));
  }
  auto dirname = hash.substr(0, 2);
  auto filename = hash.substr(2, hash.length());

  auto dirpath = repo.get_git_dir() / "objects" / dirname;
  auto filepath = dirpath / filename;

  ObjectPath path = {dirpath, filepath};
  return path;
};
std::unique_ptr<GitObject> ObjectDatabase::read(const std::string &hash,
                                                Repository &repo) {

  ObjectPath path = get_object_path(hash, repo);

  auto compressed = FileSystem::read(path.filepath);
  auto decompressed = zlib_utils::decompress(compressed);
  return GitObject::deserialize(decompressed);
}

std::string ObjectDatabase::generate_hash(GitObject &object) {
  auto content = object.serialize();
  auto hash = sha1::hash(content);
  return hash;
}

std::string ObjectDatabase::find_object(const std::string &sha,
                                        Repository &repo, bool follow) {

  // TODO: Implement later
  return sha;
}