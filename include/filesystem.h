#pragma once

#include <filesystem>
#include <string>
using namespace std;

namespace fs = std::filesystem;

namespace FileSystem {
/**
 * Write content to a file, create file if it doesn't exist.
 */
void write(const fs::path &path, const std::string &content);

/** Read and return the entire contents of a file. */
std::string read(const fs::path &path);

/**
 * Create all directories and parent directories to a path.
 */
void create_dir(const fs::path &path);

/**
 * Create a file, create parent directories recursively
 */
void create_file(const fs::path &path);

/**
 * Check if path exists
 */
bool exists(const fs::path &path);
/**
 *  Return true if path is directory, false if file or doesn't exist
 */
bool is_directory(const fs::path &path);

/**
 * Return the numbers of folders/files in the path
 */
int content_count(const fs::path &path);

/**
 * Returns a absolute path starting from "/" for the provided path
 */
fs::path absolute_path(const fs::path &path);

/**
 * Returns current working directory
 */
fs::path cwd();
} // namespace FileSystem