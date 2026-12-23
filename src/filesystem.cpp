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

std::string read(const fs::path &path) {
  if (!fs::exists(path)) {
    throw std::runtime_error("File does not exist: " + path.string());
  }

  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open file: " + path.string());
  }

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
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