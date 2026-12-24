#pragma once
#include "inicpp.h"
#include <filesystem>
using namespace std;

class Repository {
private:
  filesystem::path worktree_dir;
  filesystem::path git_dir;
  filesystem::path config_dir;

  ini::IniFile config;

  void validate_version();
  void load_config();
  void initialize();
  void setup_default_config();

public:
  /**
   * Return existing repository, or create new repository.
   */
  Repository(const filesystem::path &path, const bool create_new);
  filesystem::path get_git_dir() const;

  /**
   * Return repository if the ".git" is found in parent directory recursively.
   * Useful when running git commands in nested work tree.
   */
  static Repository find(const filesystem::path &path);

  /**
   * Return the full path to revision: HEAD, Commit SHA, Branch, Tag
   */
  std::string resolve_revision(const std::string &revision);

  filesystem::path get_path();
};