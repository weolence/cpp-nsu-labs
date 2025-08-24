cmake_minimum_required(VERSION 3.14)
project(forth)

include_directories(include)
file(GLOB SOURCES "source/*.cpp")
file(GLOB SOURCES_CMD "source/commands/*.cpp")
file(GLOB SOURCES_CSTR "source/constructions/*.cpp")
file(GLOB SOURCES_OP "source/operations/*.cpp")

add_executable(forth ${SOURCES} ${SOURCES_CMD} ${SOURCES_CSTR} ${SOURCES_OP})