#pragma once

#include <cctype>
#include <string>
#include <vector>

namespace string_utils {

inline std::vector<std::string> split(const std::string &str,
                                      const std::string &delimiter) {
  std::vector<std::string> result;

  std::size_t start = 0;
  std::size_t end;

  while ((end = str.find(delimiter, start)) != std::string::npos) {
    result.push_back(str.substr(start, end - start));
    start = end + delimiter.length();
  }

  result.push_back(str.substr(start));
  return result;
}

inline std::string strip(const std::string &str) {
  const std::string whitespace = " \t\n\r\f\v";
  size_t start = str.find_first_not_of(whitespace);

  // Return empty string if the string is all whitespace
  if (start == std::string::npos)
    return "";

  size_t end = str.find_last_not_of(whitespace);
  return str.substr(start, end - start + 1);
}

inline std::string to_lowercase(const std::string &str) {
  std::string result = str;
  for (char &character : result) {
    character =
        static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
  }
  return result;
}

inline std::string to_uppercase(const std::string &str) {
  std::string result = str;
  for (char &character : result) {
    character =
        static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
  }
  return result;
}

} // namespace string_utils