// commands.hpp
#pragma once
#include <CLI/CLI.hpp>

void setup_init(CLI::App &app);
void setup_commit(CLI::App &app);
void setup_hash_object(CLI::App &app);
void setup_cat_file(CLI::App &app);
void setup_log(
    CLI::App &app); // git log -a(optional) sha(optional: default HEAD)