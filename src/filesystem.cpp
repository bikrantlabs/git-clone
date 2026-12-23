#include "filesystem.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace FileSystem {

void write(const fs::path &path, const std::string &content) {
  if (!path.parent_path().empty()) {
    fs::create_directories(path.parent_path());
  }

  std::ofstream file(path);

  if (!file.is_open()) {
    throw std::runtime_error("Failed to create file: " + path.string());
  }

  file << content;
}

void create_dir(const fs::path &path) { fs::create_directories(path); }

void create_file(const fs::path &path) {
  if (!path.parent_path().empty()) {
    fs::create_directories(path.parent_path());
  }

  std::ofstream file(path, std::ios::app);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to create file: " + path.string());
  }
}

bool exists(const fs::path &path) { return fs::exists(path); }

bool is_directory(const fs::path &path) { return fs::is_directory(path); }

int content_count(const fs::path &path) {
  int count = 0;
  for (const auto &entry : fs::directory_iterator(path)) {
    (void)entry;
    ++count;
  }
  return count;
}

fs::path absolute_path(const fs::path &path) { return fs::canonical(path); }

fs::path cwd() { return fs::current_path(); }
} // namespace FileSystem