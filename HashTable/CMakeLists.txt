cmake_minimum_required(VERSION 3.14)
project(htable1)

# GoogleTest requires at least C++14
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
cmake_policy(SET CMP0135 NEW)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")
add_executable(htable1 ${SOURCES})

cmake_policy(SET CMP0135 NEW)

target_link_libraries(htable1 gtest_main)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -Wunused -Wreturn-type -pedantic -pedantic-errors --coverage -fprofile-arcs -ftest-coverage -fsanitize=address")

add_custom_command(TARGET htable1 POST_BUILD
  COMMAND clang-tidy ../src/hashtable.cpp -header-filter=.* -checks=google-*,cppcoreguidelines-*,-cppcoreguidelines-pro-bounds-pointer-arithmetic,-cppcoreguidelines-owning-memory,modernize-*,performance-*,clang-analyzer-*,bugprone-*,misc-*,readability-*,-readability-implicit-bool-conversion,-readability-identifier-length,-modernize-use-trailing-return-type,-misc-non-private-member-variables-in-classes,-misc-no-recursion,-cppcoreguidelines-pro-bounds-constant-array-index,-bugprone-unhandled-self-assignment ../src/list.cpp -p build
)