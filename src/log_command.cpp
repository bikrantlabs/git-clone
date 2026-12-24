#include "log_command.h"
#include "commit_object.h"
#include "git_object.h"
#include "object_database.h"
#include "repository.h"
#include <cctype>
#include <iostream>

LogCommand::LogCommand(Repository &repo) : repository(repo) {}

void LogCommand::execute(std::optional<std::string> revision) {

  std::string current = repository.resolve_revision(
      revision.value_or("HEAD")); // if sha is not passed, use HEAD

  while (!current.empty()) {
    std::unique_ptr<GitObject> obj = ObjectDatabase::read(current, repository);

    if (CommitObject *commit = dynamic_cast<CommitObject *>(obj.get())) {
      auto parents = commit->get_parents();
      std::string message = commit->getDict().message;

      std::cout << current << " " << message << std::endl;

      if (parents.empty()) {
        break; // We've reached the first commit
      }

      current = parents[0];
    }
  }
}
