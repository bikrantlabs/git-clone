#include "repository.h"
#include "filesystem.h"
#include "inicpp.h"
#include "object_database.h"
#include "string_utils.h"
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>

using namespace std;

Repository::Repository(const fs::path &path, const bool create_new = false) {
  this->worktree_dir = path;
  this->git_dir = path / ".git";
  this->config_dir = this->git_dir / "config";
  this->config = ini::IniFile();

  if (create_new) {
    // Creating new repository, skip all checks, create necessary files.
    std::cout << "Creating new repository at " << this->worktree_dir.string()
              << std::endl;

    if (!FileSystem::exists(path) || !FileSystem::exists(this->git_dir)) {
      this->initialize();
      return;
    } else {
      // Check if the path is already git repository
      size_t count = FileSystem::content_count(this->git_dir);

      if (FileSystem::exists(this->git_dir) && (count > 0)) {
        cout << (path.string() + " is already a git repository");
      }
    }
    return;
  }

  // Opening existing repository verify everything is valid
  if (!FileSystem::exists(this->git_dir)) {
    throw runtime_error("Not a git repository" + this->git_dir.string());
  }

  this->load_config();

  this->validate_version();
};
filesystem::path Repository::get_git_dir() const { return this->git_dir; }
void Repository::load_config() {
  auto config_path = this->config_dir;

  try {
    if (!FileSystem::exists(config_path)) {
      throw runtime_error("Configuration file missing at " +
                          config_path.string());
    }
    this->config.load(config_path.string());
  } catch (...) {
    throw runtime_error("Configuration file missing or invalid");
  }
}
void Repository::validate_version() {
  int version = this->config["core"]["repositoryformatversion"].as<int>();
  if (version != 0) {
    throw runtime_error("Unsupported repository format version: " +
                        std::to_string(version));
  }
  cout << "Repository format version: " << version << std::endl;
}

void Repository::initialize() {
  // Create necessary directories
  FileSystem::create_dir(this->worktree_dir);
  FileSystem::create_dir(this->git_dir);
  FileSystem::create_dir(this->git_dir / "branches");
  FileSystem::create_dir(this->git_dir / "branches");
  FileSystem::create_dir(this->git_dir / "refs" / "tags");
  FileSystem::create_dir(this->git_dir / "refs" / "heads");

  // Set default config
  FileSystem::create_file(this->config_dir);
  this->setup_default_config();
}

void Repository::setup_default_config() {
  ini::IniFile myIni;

  myIni["Foo"]["myInt"] = 1;
  this->config["core"]["repositoryformatversion"] = 0;
  this->config["core"]["filemode"] = false;
  this->config["core"]["bare"] = false;

  this->config.save(this->config_dir);
  FileSystem::write(this->git_dir / "description",
                    "Unnamed repository; edit this file 'description' to name "
                    "the repository.");
}
Repository Repository::find(const fs::path &path) {
  fs::path current = FileSystem::absolute_path(path);

  if (FileSystem::is_directory(current / ".git")) {
    return Repository(current);
  }

  fs::path parent = current.parent_path();

  if (parent == current) {
    throw std::runtime_error("No git directory");
  }

  return find(parent);
}

std::string Repository::resolve_revision(const std::string &revision) {
  std::string sha;

  if (string_utils::to_lowercase(revision) == "head") {
    fs::path head_file = this->git_dir / "HEAD";
    std::string head_content = FileSystem::read(head_file);

    auto splitted = string_utils::split(head_content, ":");
    auto ref = string_utils::strip(splitted.back());

    // Go inside referenced file: refs/head/... and read the sha
    sha = FileSystem::read(this->git_dir / ref);
    return string_utils::strip(sha); // Remove new line character

  } else {
    // Full commit sha
    sha = ObjectDatabase::find_object(revision, *this);
  }

  return sha;
}