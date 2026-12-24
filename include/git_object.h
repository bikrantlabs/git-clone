#pragma once
#include <memory>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

using HeaderList = std::vector<std::pair<std::string, std::string>>;

struct CommitOrTagDict {
  HeaderList headers;
  std::string message;
};
/**
 * GitObject interface that can be implemented by Tree, Blob, Commit, Tag.
 */
class GitObject {
public:
  virtual string type() const = 0;
  virtual string content() const = 0;
  virtual string serialize() const = 0;

  static CommitOrTagDict parse_commit_or_tag(std::string_view content);
  static std::string serialize_commit_or_tag(const CommitOrTagDict &dict);

  /**
   * GitObject's deserialize would extract the proper header from serialized
   * content And according to valid header(tree/commit/blob/tag), it would
   * construct correct object built from TreeObject, BlobObject, TagObject,
   * CommitObject
   */
  static unique_ptr<GitObject> deserialize(const string &serialized);

  virtual ~GitObject() = default;
};