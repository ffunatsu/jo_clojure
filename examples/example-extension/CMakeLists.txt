cmake_minimum_required (VERSION 3.12.0)
# project (example_extension CXX)

set(CMAKE_CXX_STANDARD 23)

add_library(example_extension SHARED "example_extension.cpp")
target_include_directories(example_extension PRIVATE "../../include")