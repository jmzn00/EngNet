cmake_minimum_required(VERSION 3.20)
project(EngNet LANGUAGES CXX)

find_path(ASIO_INCLUDE_DIR NAMES asio.hpp 
  HINTS "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/asio/include"
  REQUIRED)

find_package(Threads REQUIRED)

add_library(engnet INTERFACE)
add_library(EngNet::EngNet ALIAS engnet)

target_include_directories(engnet INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(engnet SYSTEM INTERFACE "${ASIO_INCLUDE_DIR}")
target_compile_definitions(engnet INTERFACE ASIO_STANDALONE)
target_link_libraries(engnet INTERFACE Threads::Threads)
