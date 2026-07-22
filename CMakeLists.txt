cmake_minimum_required(VERSION 3.16)
project(bloom-filter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bloom src/bloom_filter.cpp)
target_include_directories(bloom PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(bloom PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_executable(bloom_test tests/bloom_test.cpp)
target_link_libraries(bloom_test PRIVATE bloom)
add_test(NAME bloom_test COMMAND bloom_test)
