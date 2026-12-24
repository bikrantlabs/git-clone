// commands.cpp
#include "commands.h"
#include "blob.h"
#include "log_command.h"
#include "object_database.h"
#include "repository.h"
#include <CLI/CLI.hpp>
#include <iostream>
#include <memory>
#include <string>

#include "filesystem.h"

fs::path GIT_WORKTREE_DEV = "/Users/bikrant/Projects/git-clone-demo";

void setup_init(CLI::App &app) {
  auto path = std::make_shared<fs::path>(GIT_WORKTREE_DEV);
  auto *cmd = app.add_subcommand("init", "Initialize git repository");
  cmd->add_option("path", *path, "Repository path");
  cmd->callback([path] { Repository repo = Repository(*path, true); });
}

void setup_commit(CLI::App &app) {
  auto message = std::make_shared<std::string>();
  auto *cmd = app.add_subcommand("commit", "Make a git commit");
  cmd->add_option("-m,--message", *message, "Commit message")->required();
  cmd->callback([message] {
    Repository repo = Repository(GIT_WORKTREE_DEV, false);
    Blob blob("random_content");
    std::string hash = ObjectDatabase::write(blob, repo);
    std::cout << "Hash: " << hash << std::endl;
  });
}

void setup_hash_object(CLI::App &app) {
  struct Args {
    std::string path;
    bool write = false;
  };
  auto args = std::make_shared<Args>();

  auto *cmd = app.add_subcommand("hash-object", "Hash a file as a blob");
  cmd->add_option("path", args->path, "File to hash")->required();
  cmd->add_flag("-w", args->write, "Write to objects");
  cmd->callback([args] {
    Repository repo = Repository::find(GIT_WORKTREE_DEV);
    fs::path filepath = GIT_WORKTREE_DEV / args->path;
    Blob blob(FileSystem::read(filepath));
    std::string hash = ObjectDatabase::generate_hash(blob);

    if (args->write) {
      ObjectDatabase::write(blob, repo);
    }
    std::cout << "Hash: " << hash << std::endl;
  });
}

void setup_cat_file(CLI::App &app) {
  auto hash = std::make_shared<std::string>();

  auto *cmd = app.add_subcommand("cat-file", "Show an object's content");
  cmd->add_flag("-p", "Pretty-print the content")->required();
  cmd->add_option("hash", *hash, "Object SHA-1 hash")->required();

  cmd->callback([hash] {
    Repository repo = Repository::find(GIT_WORKTREE_DEV);
    auto object = ObjectDatabase::read(*hash, repo);
    std::cout << object->content() << std::endl;
  });
}

void setup_log(CLI::App &app) {
  auto sha = std::make_shared<std::string>("HEAD"); // Default head

  auto *cmd = app.add_subcommand("log", "Log commit history");
  cmd->add_option("sha", *sha, "Commit SHA to start log from");

  cmd->callback([sha] {
    Repository repo = Repository::find(GIT_WORKTREE_DEV);
    LogCommand log_command(repo);

    log_command.execute(std::optional<std::string>(*sha));
  });
}