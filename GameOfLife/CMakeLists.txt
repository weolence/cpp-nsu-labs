cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 11)
project(gameOfLife)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

include_directories(include)
file(GLOB SOURCES "source/*.cpp")

add_executable(gameOfLife ${SOURCES})
target_link_libraries(gameOfLife Qt6::Core Qt6::Widgets)