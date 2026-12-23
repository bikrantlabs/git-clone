#include "repository.h"
#include "filesystem.h"
#include "inicpp.h"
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
  FileSystem::write(this->git_dir / "descriptionk",
                    "Unnamed repository; edit this file 'description' to name "
                    "the repository.");
}

std::optional<Repository> Repository::find(const filesystem::path &path,
                                           bool required = true) {
  fs::path absolute_path = FileSystem::absolute_path(path);

  if (FileSystem::is_directory(path / ".git")) {
    return Repository(path);
  }
  // Recurse in parent/ Move one step up.
  auto parent = FileSystem::absolute_path(path / "..");

  if (parent == path) {
    // Path is root
    if (required) {
      throw runtime_error("No git directory");
    } else {
      return std::nullopt;
    }
  }
  return find(parent, required);
}