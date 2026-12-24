#include "CLI/CLI.hpp"
#include "commands.h"

int main(int argc, char *argv[]) {
  CLI::App app{"Git clone: bit"};
  argv = app.ensure_utf8(argv);

  setup_init(app);
  setup_commit(app);
  setup_hash_object(app);
  setup_cat_file(app);
  setup_log(app);

  CLI11_PARSE(app, argc, argv);

  return 0;
}