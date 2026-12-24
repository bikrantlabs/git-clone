#include "git_object.h"
#include "blob.h"
#include "commit_object.h"
#include <charconv>
#include <cstddef>
#include <memory>
#include <stdexcept>

std::unique_ptr<GitObject>
GitObject::deserialize(const std::string &serialized) {
  const auto separator = serialized.find('\0');
  if (separator == std::string::npos) {
    throw std::runtime_error("Invalid Git object: missing header separator");
  }

  const std::string header = serialized.substr(0, separator);
  const auto type_end = header.find(' ');
  if (type_end == std::string::npos) {
    throw std::runtime_error("Invalid Git object: malformed header");
  }

  const std::string object_type = header.substr(0, type_end);
  std::size_t declared_size = 0;
  const char *size_begin = header.data() + type_end + 1;
  const char *size_end = header.data() + header.size();
  const auto [parsed_end, error] =
      std::from_chars(size_begin, size_end, declared_size);
  if (error != std::errc{} || parsed_end != size_end) {
    throw std::runtime_error("Invalid Git object: invalid size");
  }

  const std::string raw_content = serialized.substr(separator + 1);
  if (raw_content.size() != declared_size) {
    throw std::runtime_error("Invalid Git object: size does not match content");
  }

  if (object_type == "blob") {
    return std::make_unique<Blob>(Blob::deserialize(raw_content));
  }
  if (object_type == "commit") {
    return std::make_unique<CommitObject>(
        CommitObject::deserialize(raw_content));
  }

  throw std::runtime_error("Unsupported Git object type: " + object_type);
}

CommitOrTagDict GitObject::parse_commit_or_tag(std::string_view content) {
  CommitOrTagDict dict;
  size_t pos = 0;

  while (pos < content.size()) {
    // Blank line, Commit message starts
    if (content[pos] == '\n') {
      // Read from next character and till the end of content.
      dict.message = content.substr(pos + 1);
      break;
    }
    // == Find Header Boundaries

    // Find the space separating the header key and its value.
    // Example: "tree abc123" -> space is between "tree" and "abc123".
    size_t space = content.find(' ', pos);

    // Find the end of the current header (newline)
    size_t end = content.find('\n', pos);

    // == Handle multiline header values

    // Git allows header to span multiple lines, the new line starts with a
    // <space> for continuation. Keep extending the header until we reach a line
    // that doesn't start with a space.
    while (end != std::string_view::npos && end + 1 < content.size() &&
           content[end + 1] == ' ') {
      end = content.find('\n', end + 1);
    }

    // == Validate Header Structure

    // A valid header must contain:
    // - A space separating its key and value.
    // - A terminating newline.
    // - The separator must appear before the newline.

    if (space == std::string_view::npos || end == std::string_view::npos ||
        space > end) {
      throw std::runtime_error("malformed commit or tag");
    }

    // == Extract header key and value

    // Extract the key before the first space.
    std::string key{content.substr(pos, space - pos)};

    // Extract everything after the first space until the header ends.
    std::string value{content.substr(space + 1, end - space - 1)};

    // == Normalize multiline header values(for gpg signatures)

    // Continuation lines have a leading space. Remove that space while
    // preserving new lines Example: "signature\n line1\n line2" Becomes:
    // "signature\nline1\nline2"
    for (size_t i = value.find("\n "); i != std::string::npos;
         i = value.find("\n ", i + 1)) {
      value.erase(i + 1, 1);
    }

    // == Store the header
    dict.headers.emplace_back(std::move(key), std::move(value));

    // Move past the newline to the beginning of the next header.
    pos = end + 1;
  }

  return dict;
}

std::string GitObject::serialize_commit_or_tag(const CommitOrTagDict &dict) {
  std::string content;

  // Serialize Headers

  for (const auto &[key, value] : dict.headers) {
    content += key + " ";

    for (char c : value) {
      content += c;

      // Every continuation line must begin with a space.
      if (c == '\n') {
        content += " ";
      }
    }

    content += "\n";
  }

  // Separate headers from message

  // An empty line marks the end of headers.
  content += "\n";

  // Append message

  content += dict.message;

  return content;
}