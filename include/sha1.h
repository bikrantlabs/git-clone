#pragma once
#include <openssl/evp.h>
#include <string>

namespace sha1 {

inline std::string hash(std::string &data) {
  unsigned char hash[EVP_MAX_MD_SIZE];
  unsigned int length = 0;

  if (EVP_Digest(data.data(), data.size(), hash, &length, EVP_sha1(),
                 nullptr) != 1) {
    throw std::runtime_error("SHA-1 failed");
  }

  // convert raw bytes to a hex string
  std::string hex;
  char buf[3];
  for (unsigned int i = 0; i < length; ++i) {
    std::snprintf(buf, sizeof(buf), "%02x", hash[i]);
    hex += buf;
  }
  return hex;
}
} // namespace sha1