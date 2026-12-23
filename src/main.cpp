#include "CLI/CLI.hpp"
#include "filesystem.h"
#include "repository.h"
#include <iostream>
int main(int argc, char *argv[]) {
  CLI::App app{"Git clone: bit"};
  argv = app.ensure_utf8(argv);

  std::string repo_path = FileSystem::cwd();
  auto *init_cmd = app.add_subcommand("init", "Initialize git reposotiry");
  init_cmd->add_option("path", repo_path, "Add repo path");

  auto *commit_cmd = app.add_subcommand("commit", "Make a git commit");
  std::string commit_msg;
  commit_cmd->add_option("-m, --message", commit_msg, "Commit message");

  CLI11_PARSE(app, argc, argv);

  if (app.got_subcommand(init_cmd)) {
    // TODO: If path is not supplied, get the current path from where process is
    // running
    Repository repo = Repository(repo_path, true);
  } else if (app.got_subcommand(commit_cmd)) {
    std::cout << "Commit msg: " << commit_msg << std::endl;
  }

  return 0;
}