cmake_minimum_required(VERSION 3.20)
project(skillmenu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_library(skillmenu-core STATIC
  core/src/skillstuff.cpp
  core/src/attrstuff.cpp
  core/src/classstuff.cpp
  core/src/management.cpp
)

target_include_directories(skillmenu-core PUBLIC core/include)
find_package(nlohmann_json REQUIRED)
target_link_libraries(skillmenu-core PUBLIC nlohmann_json::nlohmann_json)

# TUI executable
add_executable(skillmenu core/apps/main.cpp)
target_link_libraries(skillmenu PRIVATE skillmenu-core)


# ImGui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)
file(GLOB IMGUI_SOURCES 
  ${IMGUI_DIR}/*.cpp
  ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# GUI executable
add_executable(skillmenu-gui
  gui/apps/main.cpp
  gui/src/brush.cpp
  gui/src/doodles.cpp
  gui/src/theme.cpp
  ${IMGUI_SOURCES}
)

target_include_directories(skillmenu-gui PRIVATE 
  gui/include
  ${IMGUI_DIR}
  ${IMGUI_DIR}/backends
)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(OpenGL REQUIRED)

target_link_libraries(skillmenu-gui PRIVATE 
  skillmenu-core
  SDL2::SDL2
  SDL2_image::SDL2_image
  OpenGL::GL
  ${CMAKE_DL_LIBS}  # For dlopen
)

# Copy data files to binary directory
configure_file(${CMAKE_SOURCE_DIR}/data/skills.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/skills.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/data/classes.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/classes.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/data/config.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config.json COPYONLY)

configure_file(${CMAKE_SOURCE_DIR}/gui/assets/Kingthings\ Petrock.ttf 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/Kingthings\ Petrock.ttf COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/gui/assets/Kingthings\ Petrock\ light.ttf 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/Kingthings\ Petrock\ light.ttf COPYONLY)

configure_file(${CMAKE_SOURCE_DIR}/gui/assets/skillmenuBG.png 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/skillmenuBG.png COPYONLY)
