cmake_minimum_required(VERSION 3.20)
project(git-clone CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ZLIB REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(CLI11 REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(git-clone ${SOURCES})

target_include_directories(git-clone PRIVATE
  ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(git-clone PRIVATE
  ZLIB::ZLIB
  OpenSSL::Crypto
  CLI11::CLI11)