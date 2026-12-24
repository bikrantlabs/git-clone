#pragma once

#include "repository.h"
#include <optional>

class LogCommand {
private:
  Repository &repository;

public:
  explicit LogCommand(Repository &repository);

  /**
  * git log --oneline
  * git log 9dc3e2f3
  * git log <- Start from HEAD

  */
  void execute(std::optional<std::string> sha);
};