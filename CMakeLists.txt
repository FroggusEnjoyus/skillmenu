cmake_minimum_required(VERSION 3.20)
project(skillmenu LANGUAGES CXX)
# Initialize submodules if not done
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${CMAKE_SOURCE_DIR}/.git")
  option(GIT_SUBMODULE "Check submodules during build" ON)
  if(GIT_SUBMODULE)
    message(STATUS "Submodule update")
    execute_process(COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive
                    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
                    RESULT_VARIABLE GIT_SUBMODULE_RESULT)
    if(NOT GIT_SUBMODULE_RESULT EQUAL "0")
      message(FATAL_ERROR "git submodule update --init failed")
    endif()
  endif()
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find packages first
add_subdirectory(external/nlohmann_json)
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(OpenGL REQUIRED)

# Core library
add_library(skillmenu-core STATIC
  core/src/skillstuff.cpp
  core/src/attrstuff.cpp
  core/src/classstuff.cpp
  core/src/management.cpp
  core/src/quiz.cpp
)
target_include_directories(skillmenu-core PUBLIC core/include)
target_link_libraries(skillmenu-core PUBLIC nlohmann_json::nlohmann_json)

# TUI executable
add_executable(skillmenu core/apps/main.cpp)
target_link_libraries(skillmenu PRIVATE skillmenu-core)

# GUI library
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)
file(GLOB IMGUI_SOURCES 
  ${IMGUI_DIR}/*.cpp
  ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

add_library(skillmenu-guilib STATIC
  gui/src/brush.cpp
  gui/src/doodles.cpp
  gui/src/theme.cpp
  ${IMGUI_SOURCES}
)
target_include_directories(skillmenu-guilib PUBLIC
  gui/include
  ${IMGUI_DIR}
  ${IMGUI_DIR}/backends
)
target_link_libraries(skillmenu-guilib PUBLIC
  skillmenu-core
  SDL2::SDL2
  SDL2_image::SDL2_image
  OpenGL::GL
)

# GUI executable (inherits everything from skillmenu-guilib)
add_executable(skillmenu-gui gui/apps/main.cpp)
target_link_libraries(skillmenu-gui PRIVATE 
  skillmenu-guilib
  ${CMAKE_DL_LIBS}
)

# Copy data files
configure_file(${CMAKE_SOURCE_DIR}/data/skills.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/skills.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/data/classes.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/classes.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/data/config.json ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config.json COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/gui/assets/Kingthings\ Petrock.ttf 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/Kingthings\ Petrock.ttf COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/gui/assets/Kingthings\ Petrock\ light.ttf 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/Kingthings\ Petrock\ light.ttf COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/gui/assets/skillmenuBG.png 
               ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/skillmenuBG.png COPYONLY)

# Install
install(TARGETS skillmenu-gui
    RUNTIME DESTINATION $ENV{HOME}/.local/bin
)

install(FILES
    ${CMAKE_SOURCE_DIR}/data/skills.json
    ${CMAKE_SOURCE_DIR}/data/config.json
    ${CMAKE_SOURCE_DIR}/data/classes.json
    DESTINATION $ENV{HOME}/.config/skillmenu
)

install(FILES
    ${CMAKE_SOURCE_DIR}/gui/assets/skillmenuBG.png
    ${CMAKE_SOURCE_DIR}/gui/assets/scrollbar.png
    ${CMAKE_SOURCE_DIR}/gui/assets/scrollbarHandle.png
    "${CMAKE_SOURCE_DIR}/gui/assets/Kingthings Petrock.ttf"
    "${CMAKE_SOURCE_DIR}/gui/assets/Kingthings Petrock light.ttf"
    DESTINATION $ENV{HOME}/.config/skillmenu/assets
)

configure_file(
    ${CMAKE_SOURCE_DIR}/skillmenu.desktop.in
    ${CMAKE_BINARY_DIR}/skillmenu.desktop
)
install(FILES ${CMAKE_BINARY_DIR}/skillmenu.desktop
    DESTINATION $ENV{HOME}/.local/share/applications
)
