cmake_minimum_required(VERSION 3.20)
project(skillmenu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(skillmenu
  core/apps/main.cpp
  core/src/skillstuff.cpp
  core/src/attrstuff.cpp
  core/src/classstuff.cpp
  core/src/management.cpp
)

target_include_directories(skillmenu PRIVATE core/include)

find_package(nlohmann_json REQUIRED)
target_link_libraries(skillmenu PRIVATE nlohmann_json::nlohmann_json)

# Copy data files to binary directory
configure_file(${CMAKE_SOURCE_DIR}/data/skills.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/skills.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/data/classes.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/classes.json COPYONLY)
