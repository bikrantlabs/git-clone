#pragma once
#include <zlib.h>

#include <stdexcept>
#include <string>

namespace zlib_utils {

inline std::string compress(const std::string &data) {
  uLongf size = compressBound(data.size());
  std::string out(size, '\0');

  int result =
      ::compress(reinterpret_cast<Bytef *>(out.data()), &size,
                 reinterpret_cast<const Bytef *>(data.data()), data.size());

  if (result != Z_OK) {
    throw std::runtime_error("zlib compression failed");
  }

  out.resize(size); // shrink to the actual compressed size
  return out;
}

inline std::string decompress(const std::string &data) {
  z_stream stream{};
  if (inflateInit(&stream) != Z_OK) {
    throw std::runtime_error("inflateInit failed");
  }

  stream.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(data.data()));
  stream.avail_in = static_cast<uInt>(data.size());

  std::string out;
  char buffer[4096];
  int result;

  do {
    stream.next_out = reinterpret_cast<Bytef *>(buffer);
    stream.avail_out = sizeof(buffer);

    result = inflate(&stream, Z_NO_FLUSH);

    if (result != Z_OK && result != Z_STREAM_END) {
      inflateEnd(&stream);
      throw std::runtime_error("zlib decompression failed");
    }

    out.append(buffer, sizeof(buffer) - stream.avail_out);
  } while (result != Z_STREAM_END);

  inflateEnd(&stream);
  return out;
}

} // namespace zlib_utils