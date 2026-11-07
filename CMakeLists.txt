cmake_minimum_required(VERSION 3.27.7)

set(CMAKE_CXX_STANDARD 20)

project(Benchmarker LANGUAGES CXX)

add_subdirectory(benchmarker)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
  add_subdirectory(test)
endif()
